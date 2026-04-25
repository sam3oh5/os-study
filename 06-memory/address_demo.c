/*
 * address_demo.c
 *
 * 프로세스마다 독립된 가상 주소공간을 가진다는 것을 보여준다.
 * 같은 프로그램을 두 번 실행해도 같은 변수의 "가상 주소"가 비슷하게 나오지만
 * 그 두 주소는 완전히 다른 물리 메모리를 가리킨다.
 *
 * (ASLR 때문에 매번 주소가 살짝 달라질 수 있다.
 *  비활성화하려면: setarch `uname -m` -R ./address_demo)
 *
 * 빌드: gcc -Wall address_demo.c -o address_demo
 * 실행: ./address_demo & ./address_demo
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int   global_var = 42;
static int bss_var;

int main(void)
{
    int local_var = 1;
    int *heap_var = malloc(sizeof(int));
    *heap_var = 7;

    printf("pid          = %d\n", getpid());
    printf("text(main)   = %p\n", (void *)main);
    printf("data(global) = %p\n", (void *)&global_var);
    printf("bss          = %p\n", (void *)&bss_var);
    printf("heap         = %p\n", (void *)heap_var);
    printf("stack(local) = %p\n", (void *)&local_var);

    free(heap_var);
    return 0;
}
