/*
 * address_demo.c
 * ----------------------------------------------------------------------
 * 목적: 프로세스마다 "독립된 가상 주소공간" 을 가진다는 사실을 눈으로 확인.
 *
 *   같은 프로그램을 두 번 실행하면, 변수의 가상 주소는 비슷하게 보이지만
 *   실제로는 서로 완전히 다른 물리 메모리에 있다 (서로의 메모리를 못 본다).
 *
 *   ASLR(주소 무작위화) 때문에 매번 살짝 다르게 보일 수 있음.
 *   비활성화하려면 (리눅스):  setarch `uname -m` -R ./address_demo
 *
 * 메모리 영역 복습:
 *     text  : 코드 (함수 등)         <- 실행만 가능, 보통 read-only
 *     data  : 초기화된 전역/static
 *     bss   : 0 으로 초기화된 전역/static
 *     heap  : malloc 으로 할당받는 곳, 위로 자람
 *     stack : 지역 변수 / 함수 호출, 아래로 자람
 *
 * 빌드: gcc -Wall address_demo.c -o address_demo
 * 실행: ./address_demo & ./address_demo     (두 번 동시에 띄워서 비교)
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>      /* getpid */

/* 초기값이 있는 전역 -> data 영역 */
int   global_var = 42;

/* static + 초기화 없음 -> bss 영역 (0 으로 시작) */
static int bss_var;

int main(void)
{
    /* 지역 변수 -> stack */
    int local_var = 1;

    /* malloc(8) 처럼 동적 할당 -> heap.
     * 반환 타입 void* 를 int* 로 받는 자동 변환이 일어남.
     * 다 쓴 뒤 free() 로 반드시 반납해야 함. */
    int *heap_var = malloc(sizeof(int));
    *heap_var = 7;        /* "heap_var 가 가리키는 곳에 7 을 쓴다" */

    printf("pid          = %d\n", getpid());

    /* %p 는 "주소를 16진수로" 출력. (void*) 캐스팅은 형식 일치를 위해 관례적으로 붙임. */
    printf("text(main)   = %p\n", (void *)main);          /* 함수 자체의 주소 */
    printf("data(global) = %p\n", (void *)&global_var);   /* &x = x 의 주소 */
    printf("bss          = %p\n", (void *)&bss_var);
    printf("heap         = %p\n", (void *)heap_var);      /* heap_var 자체가 이미 주소 */
    printf("stack(local) = %p\n", (void *)&local_var);

    free(heap_var);       /* heap 반납. 이걸 안 하면 메모리 누수 */
    return 0;
}
