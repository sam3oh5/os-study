/*
 * deadlock_fix.c
 *
 * 데드락 해결 = "락 순서 통일(lock ordering)".
 * 두 스레드 모두 lock1 -> lock2 순서로 잡도록 강제.
 *
 * 빌드: gcc -Wall -O2 -pthread deadlock_fix.c -o deadlock_fix
 * 실행: ./deadlock_fix
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

static pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;

static void critical(const char *name)
{
    pthread_mutex_lock(&lock1);
    pthread_mutex_lock(&lock2);
    printf("[%s] in critical section\n", name);
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
}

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
