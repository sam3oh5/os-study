/*
 * producer_consumer.c
 * ----------------------------------------------------------------------
 * 목적: 유한 크기 버퍼를 사이에 두고
 *       생산자(P) 는 데이터를 넣고, 소비자(C) 는 꺼낸다.
 *       조건:
 *         - 버퍼가 가득 차면 생산자는 자고, 빈 자리가 생기면 깨워야 함
 *         - 버퍼가 비어있으면 소비자는 자고, 데이터가 들어오면 깨워야 함
 *
 * 사용 도구:
 *   - mutex             : 공유 변수(buf, head, tail, count) 보호
 *   - condition variable: "특정 조건이 될 때까지 자기" + "조건 충족되면 깨우기"
 *
 * 파이썬 비유:
 *   queue.Queue(maxsize=4) 의 내부 구현이 거의 이런 구조.
 *
 * 빌드: gcc -Wall -O2 -pthread producer_consumer.c -o producer_consumer
 * 실행: ./producer_consumer
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>      /* usleep */

#define BUF_SIZE 4       /* 버퍼 칸 수 */
#define ITEMS    10      /* 생산/소비할 총 아이템 수 */

/* 원형(circular) 큐: head 에서 빼고, tail 에 넣는다. count 로 현재 개수 추적. */
static int buf[BUF_SIZE];
static int head = 0, tail = 0, count = 0;

static pthread_mutex_t lock      = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  not_full  = PTHREAD_COND_INITIALIZER;  /* "안 꽉찼다" 신호 */
static pthread_cond_t  not_empty = PTHREAD_COND_INITIALIZER;  /* "비어있지 않다" 신호 */

static void *producer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= ITEMS; i++) {
        pthread_mutex_lock(&lock);

        /* while (조건이 안 맞으면) wait
         * → if 가 아닌 while 인 이유: spurious wakeup(이유 없는 깨어남) 대비.
         *
         * pthread_cond_wait(&cv, &lock):
         *   1) lock 을 자동으로 풀어주고 잠든다
         *   2) 누가 signal 하면 깨어나서 다시 lock 을 잡고 리턴
         *   파이썬: cond.wait()
         */
        while (count == BUF_SIZE)
            pthread_cond_wait(&not_full, &lock);

        /* === 임계 구역: buf 에 한 칸 채움 === */
        buf[tail] = i;
        tail = (tail + 1) % BUF_SIZE;       /* 원형 인덱스 회전 */
        count++;
        printf("[P] produced %d (count=%d)\n", i, count);

        /* "비어있지 않다" 를 기다리던 소비자가 있으면 깨우기 */
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&lock);

        usleep(50 * 1000);   /* 50ms 잠시 쉬기 (시연용 속도 조절) */
    }
    return NULL;
}

static void *consumer(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITEMS; i++) {
        pthread_mutex_lock(&lock);

        while (count == 0)
            pthread_cond_wait(&not_empty, &lock);

        int v = buf[head];
        head = (head + 1) % BUF_SIZE;
        count--;
        printf("[C] consumed %d (count=%d)\n", v, count);

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&lock);

        usleep(120 * 1000);  /* 120ms - 일부러 생산보다 느리게 */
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
