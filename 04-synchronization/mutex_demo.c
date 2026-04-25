/*
 * mutex_demo.c
 * ----------------------------------------------------------------------
 * 목적: 02장 pthread_demo 의 race condition 을 mutex 로 해결한 버전.
 *       이번엔 결과가 정확히 2 * N 으로 나온다.
 *
 * mutex (mutual exclusion lock) =
 *   "한 번에 한 스레드만 들어갈 수 있는 잠금장치".
 *   파이썬: with threading.Lock(): ...  와 같은 역할.
 *
 * 빌드: gcc -Wall -O2 -pthread mutex_demo.c -o mutex_demo
 * 실행: ./mutex_demo
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <pthread.h>

#define N 1000000

static long counter = 0;

/* 락 객체. PTHREAD_MUTEX_INITIALIZER 는 "기본값으로 초기화" 라는 매크로.
 * 동적으로 만들고 싶으면 pthread_mutex_init / _destroy 를 따로 호출해야 한다. */
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < N; i++) {
        /* lock() 호출 시점:
         *   다른 스레드가 이미 잡고 있으면 → 풀릴 때까지 여기서 대기.
         *   안 잡혀 있으면 → 즉시 잠그고 진행. */
        pthread_mutex_lock(&lock);

        counter++;                  /* <-- 임계 구역 (한 번에 한 스레드만) */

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
