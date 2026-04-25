/*
 * pthread_demo.c
 * ----------------------------------------------------------------------
 * 목적: 두 스레드가 공유 변수 counter 를 동시에 증가시키며
 *       동기화 없을 때 race condition 이 생기는 것을 직접 본다.
 *
 *   기대값: 2 * N
 *   실제값: 거의 항상 2 * N 보다 작음 (lost update)
 *
 * 왜 작아지나?
 *   counter++ 는 사실 3단계:  읽기 -> +1 -> 쓰기
 *   두 스레드가 "읽기"를 같은 값으로 해버리면 한쪽 +1 이 사라진다.
 *
 * 파이썬 비유:
 *   threading.Thread(target=worker).start() 를 두 번 한 것과 거의 같음.
 *   (단, CPython 의 GIL 때문에 파이썬에서는 이 race 가 잘 안 보일 수 있다.
 *    C 는 GIL 이 없어서 멀티코어에서 그대로 깨진다.)
 *
 * 빌드: gcc -Wall -O2 -pthread pthread_demo.c -o pthread_demo
 *       (-pthread 옵션 = POSIX 스레드 라이브러리 링크)
 * 실행: ./pthread_demo
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <pthread.h>     /* pthread_create / pthread_join 등 */

#define N 1000000        /* 매크로 상수. 컴파일 타임에 1000000 으로 치환됨. */

/* static = "이 파일 안에서만 보이는 전역 변수" (파이썬에는 직접 대응 없음). */
static long counter = 0;

/*
 * 스레드 시작 함수의 시그니처는 반드시 다음과 같아야 한다:
 *      void *함수이름(void *arg)
 *
 * void* 는 "어떤 타입이든 가리키는 포인터" = 파이썬의 Any 같은 느낌.
 * 여기선 인자를 안 쓰므로 (void)arg; 로 "안 쓴다" 표시 (컴파일러 경고 방지).
 */
static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < N; i++) {
        counter++;          /* <-- 여기서 race 발생 */
    }
    return NULL;            /* 반환할 게 없으면 NULL (파이썬 None) */
}

int main(void)
{
    /* pthread_t 는 스레드 핸들(식별자) 타입. 그냥 변수라고 생각하면 됨. */
    pthread_t t1, t2;

    /* pthread_create(&핸들, 속성, 시작함수, 인자):
     *   - &t1 : t1 변수의 "주소" -> 함수가 거기에 핸들을 써준다
     *   - NULL: 기본 속성
     *   - worker: 스레드가 실행할 함수의 "주소" (함수명만 쓰면 주소가 됨)
     *   - NULL: worker 에 전달할 인자 (없음)
     *
     * 파이썬 비유:  t1 = threading.Thread(target=worker); t1.start()
     */
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);

    /* 두 스레드가 끝날 때까지 대기. 파이썬 t.join() 과 동일한 의미. */
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    /* %ld = long 타입 정수 출력. (long)2*N 은 정수 오버플로 방지를 위한 캐스팅. */
    printf("expected = %ld\n", (long)2 * N);
    printf("actual   = %ld\n", counter);
    return 0;
}
