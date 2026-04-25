/*
 * mutex_demo.c
 *
 * 02장 pthread_demo 의 race condition 을 mutex 로 고친 버전.
 * 결과는 정확히 2 * N 이 된다.
 *
 * 빌드: gcc -Wall -O2 -pthread mutex_demo.c -o mutex_demo
 * 실행: ./mutex_demo
 */

#include <stdio.h>
#include <pthread.h>

#define N 1000000

static long counter = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < N; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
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
