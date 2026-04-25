/*
 * deadlock_demo.c
 * ----------------------------------------------------------------------
 * 목적: 두 스레드가 두 개의 락을 "반대 순서" 로 잡으면 데드락이 걸리는 모습.
 *
 *   thread A: lock1 잡고 → lock2 기다림
 *   thread B: lock2 잡고 → lock1 기다림
 *
 *   결과: 서로 상대가 풀어주길 기다리며 영원히 멈춤. (Coffman 4조건 모두 성립)
 *
 * 빌드: gcc -Wall -O2 -pthread deadlock_demo.c -o deadlock_demo
 * 실행: ./deadlock_demo   ← 몇 초 안에 멈춰버림. Ctrl+C 로 종료.
 *
 * 분석 팁: 다른 터미널에서
 *      pstack <pid>          (스레드별 스택 출력)
 *      gdb -p <pid>          그 다음 (gdb) info threads, thread N, where
 *  로 두 스레드가 어떤 mutex 에서 멈췄는지 확인할 수 있다.
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>      /* sleep */

static pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;

static void *threadA(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock1);                 /* 1단계: A 가 lock1 획득 */
    printf("[A] got lock1\n");

    /* sleep(1) = 1초 멈춤. 일부러 느리게 해서 B 가 그 사이 lock2 를 잡게 함.
     * 이 sleep 이 없으면 너무 빨라서 데드락이 우연히 안 일어날 수도 있음. */
    sleep(1);

    printf("[A] waiting lock2...\n");
    pthread_mutex_lock(&lock2);                 /* 여기서 영원히 대기 */
    printf("[A] got lock2 (will not print under deadlock)\n");

    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

static void *threadB(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock2);                 /* B 는 반대로 lock2 부터 */
    printf("[B] got lock2\n");
    sleep(1);
    printf("[B] waiting lock1...\n");
    pthread_mutex_lock(&lock1);                 /* 여기서 영원히 대기 */
    printf("[B] got lock1 (will not print under deadlock)\n");

    pthread_mutex_unlock(&lock1);
    pthread_mutex_unlock(&lock2);
    return NULL;
}

int main(void)
{
    pthread_t a, b;
    pthread_create(&a, NULL, threadA, NULL);
    pthread_create(&b, NULL, threadB, NULL);
    pthread_join(a, NULL);    /* 데드락이면 여기서 영원히 막힘 */
    pthread_join(b, NULL);
    return 0;
}
