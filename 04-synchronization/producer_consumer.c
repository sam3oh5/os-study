/*
 * producer_consumer.c
 *
 * 유한 버퍼 생산자-소비자 문제를 mutex + condition variable 로 구현.
 *
 * 빌드: gcc -Wall -O2 -pthread producer_consumer.c -o producer_consumer
 * 실행: ./producer_consumer
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUF_SIZE 4
#define ITEMS    10

static int buf[BUF_SIZE];
static int head = 0, tail = 0, count = 0;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  not_full  = PTHREAD_COND_INITIALIZER;
static pthread_cond_t  not_empty = PTHREAD_COND_INITIALIZER;

static void *producer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= ITEMS; i++) {
        pthread_mutex_lock(&lock);
        while (count == BUF_SIZE)             /* 가득 차면 대기 */
            pthread_cond_wait(&not_full, &lock);

        buf[tail] = i;
        tail = (tail + 1) % BUF_SIZE;
        count++;
        printf("[P] produced %d (count=%d)\n", i, count);

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&lock);
        usleep(50 * 1000);
    }
    return NULL;
}

static void *consumer(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITEMS; i++) {
        pthread_mutex_lock(&lock);
        while (count == 0)                    /* 비었으면 대기 */
            pthread_cond_wait(&not_empty, &lock);

        int v = buf[head];
        head = (head + 1) % BUF_SIZE;
        count--;
        printf("[C] consumed %d (count=%d)\n", v, count);

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&lock);
        usleep(120 * 1000);
    }
    return NULL;
}

int main(void)
{
    pthread_t pt, ct;
    pthread_create(&pt, NULL, producer, NULL);
    pthread_create(&ct, NULL, consumer, NULL);
    pthread_join(pt, NULL);
    pthread_join(ct, NULL);
    return 0;
}
