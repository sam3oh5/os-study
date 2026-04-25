/*
 * page_fault_demo.c
 *
 * 큰 배열을 (1) 순차 접근 vs (2) 큰 stride 임의 접근으로 돌면서
 * 지역성(locality) 이 성능에 끼치는 영향을 측정한다.
 *
 * 빌드: gcc -Wall -O2 page_fault_demo.c -o page_fault_demo
 * 실행: ./page_fault_demo
 * 보너스: /usr/bin/time -v ./page_fault_demo  (page fault 횟수 확인)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MB         (1024UL * 1024UL)
#define ARRAY_MB   256                       /* 256MB */
#define N          (ARRAY_MB * MB / sizeof(int))
#define PAGE_INTS  (4096 / sizeof(int))      /* 4KB 페이지에 들어가는 int 수 */

static double elapsed(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9;
}

int main(void)
{
    int *arr = malloc(N * sizeof(int));
    if (!arr) { perror("malloc"); return 1; }

    /* 1) 순차 접근: 같은 페이지 안의 값들을 연속 사용 -> 캐시/TLB 친화적 */
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    long sum = 0;
    for (size_t i = 0; i < N; i++) sum += arr[i];
    clock_gettime(CLOCK_MONOTONIC, &t1);
    printf("sequential : %.3fs (sum=%ld)\n", elapsed(t0, t1), sum);

    /* 2) 페이지 단위 stride 접근: 매 접근마다 다른 페이지 -> TLB miss 폭증 */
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
