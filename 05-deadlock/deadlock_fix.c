/*
 * deadlock_fix.c
 * ----------------------------------------------------------------------
 * 목적: 데드락 해결 = "락 순서 통일(lock ordering)".
 *
 *   양쪽 스레드 모두 항상 lock1 → lock2 순서로 잡게 한다.
 *   이렇게 하면 Coffman 4조건 중 "순환 대기(circular wait)" 가 깨져
 *   데드락이 원천적으로 발생할 수 없다.
 *
 * 빌드: gcc -Wall -O2 -pthread deadlock_fix.c -o deadlock_fix
 * 실행: ./deadlock_fix
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

static pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;

/* 임계 구역에 들어가는 공통 절차를 함수로 빼서, 양쪽 스레드가 같은 락 순서를 따르게 강제. */
static void critical(const char *name)
{
    pthread_mutex_lock(&lock1);     /* 항상 lock1 먼저 */
    pthread_mutex_lock(&lock2);     /* 그다음 lock2 */

    printf("[%s] in critical section\n", name);

    pthread_mutex_unlock(&lock2);   /* 풀 때는 보통 잡은 역순 */
    pthread_mutex_unlock(&lock1);
}

/* 한 줄 함수 정의: 같은 패턴이 반복될 뿐. 3번씩 critical 호출. */
static void *threadA(void *arg) { (void)arg; for (int i=0;i<3;i++) { critical("A"); usleep(100000); } return NULL; }
static void *threadB(void *arg) { (void)arg; for (int i=0;i<3;i++) { critical("B"); usleep(100000); } return NULL; }

int main(void)
{
    pthread_t a, b;
    pthread_create(&a, NULL, threadA, NULL);
    pthread_create(&b, NULL, threadB, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    puts("done (no deadlock)");
    return 0;
}
