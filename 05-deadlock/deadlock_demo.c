/*
 * deadlock_demo.c
 *
 * 두 스레드가 두 개의 락을 "반대 순서"로 잡으면서 데드락이 걸리는 모습.
 *   - thread A: lock1 -> lock2
 *   - thread B: lock2 -> lock1
 *
 * 빌드: gcc -Wall -O2 -pthread deadlock_demo.c -o deadlock_demo
 * 실행: ./deadlock_demo  (몇 초 안에 멈춤. Ctrl+C 로 종료)
 *
 * 분석: 다른 터미널에서 `pstack <pid>` 또는 `gdb -p <pid>` 로
 *       두 스레드가 어떤 mutex 에서 멈춰있는지 확인.
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

static pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;

static void *threadA(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock1);
    printf("[A] got lock1\n");
    sleep(1);                          /* B 가 lock2 를 잡을 시간 */
    printf("[A] waiting lock2...\n");
    pthread_mutex_lock(&lock2);
    printf("[A] got lock2 (will not print under deadlock)\n");
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

static void *threadB(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&lock2);
    printf("[B] got lock2\n");
    sleep(1);
    printf("[B] waiting lock1...\n");
    pthread_mutex_lock(&lock1);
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
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    return 0;
}
