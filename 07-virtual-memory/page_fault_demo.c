/*
 * page_fault_demo.c
 * ----------------------------------------------------------------------
 * 목적: 256MB 짜리 큰 배열을 두 가지 방식으로 순회하며
 *       "지역성(locality)" 이 성능에 얼마나 영향을 주는지 측정.
 *
 *   (1) 순차 접근  : arr[0], arr[1], arr[2], ...
 *       → 같은 페이지·캐시라인 안의 값을 연속으로 사용. 빠름.
 *
 *   (2) 페이지 stride 접근 : arr[0], arr[1024], arr[2048], ...
 *       → 매 접근마다 새 페이지로 점프. TLB miss + 캐시 miss 폭증. 느림.
 *
 *   같은 데이터 크기, 같은 연산 횟수인데도 시간이 크게 차이나는 걸 본다.
 *
 * 빌드: gcc -Wall -O2 page_fault_demo.c -o page_fault_demo
 * 실행: ./page_fault_demo
 * 보너스: /usr/bin/time -v ./page_fault_demo
 *         (출력의 "minor/major page faults" 항목을 비교)
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* UL = unsigned long. 큰 수에서 32비트 곱셈 오버플로 방지용 접미사. */
#define MB         (1024UL * 1024UL)
#define ARRAY_MB   256                              /* 256 MB */
#define N          (ARRAY_MB * MB / sizeof(int))    /* 배열 길이 (int 개수) */
#define PAGE_INTS  (4096 / sizeof(int))             /* 4KB 페이지에 들어가는 int 수 = 1024 */

/* 두 시각 사이 경과를 초 단위로 환산. struct timespec 은 초+나노초 한 쌍. */
static double elapsed(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9;
}

int main(void)
{
    /* size_t 곱셈으로 해도 N * 4 = 256MB. malloc 은 그만큼의 메모리를 요청. */
    int *arr = malloc(N * sizeof(int));
    if (!arr) { perror("malloc"); return 1; }       /* !arr = arr 가 NULL 인지 검사 */

    struct timespec t0, t1;

    /* ============ (1) 순차 접근 ============ */
    clock_gettime(CLOCK_MONOTONIC, &t0);            /* 시작 시각 기록 */
    long sum = 0;
    for (size_t i = 0; i < N; i++) sum += arr[i];   /* 모든 원소 한 번씩 */
    clock_gettime(CLOCK_MONOTONIC, &t1);            /* 끝 시각 기록 */
    printf("sequential : %.3fs (sum=%ld)\n", elapsed(t0, t1), sum);

    /* ============ (2) 페이지 단위 stride 접근 ============
     * 같은 N 개의 원소를 방문하지만, "각 페이지의 0번 인덱스 → 모두의 1번 → ..."
     * 식으로 페이지를 1024번 빙빙 돌면서 읽는다.
     * 캐시/TLB 가 거의 매 접근마다 miss 됨 → 훨씬 느림.
     */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    sum = 0;
    for (size_t off = 0; off < PAGE_INTS; off++)
        for (size_t i = off; i < N; i += PAGE_INTS)
            sum += arr[i];
    clock_gettime(CLOCK_MONOTONIC, &t1);
    printf("page stride: %.3fs (sum=%ld)\n", elapsed(t0, t1), sum);

    free(arr);
    return 0;
}
