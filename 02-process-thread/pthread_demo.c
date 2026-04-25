/*
 * pthread_demo.c
 *
 * 두 스레드가 공유 변수 counter 를 동시에 증가시키며
 * 동기화 없이 race condition 이 발생하는 모습을 보여준다.
 *
 * 기대값: 2 * N
 * 실제값: 거의 항상 2 * N 보다 작음 (lost update)
 *
 * 빌드: gcc -Wall -O2 -pthread pthread_demo.c -o pthread_demo
 * 실행: ./pthread_demo
 */

#include <stdio.h>
#include <pthread.h>

#define N 1000000

static long counter = 0;

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < N; i++) {
        counter++;          /* read-modify-write -> 원자적이지 않음 */
    }
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("expected = %ld\n", (long)2 * N);
    printf("actual   = %ld\n", counter);
    return 0;
}
