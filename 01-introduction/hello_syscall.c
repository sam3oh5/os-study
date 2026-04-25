/*
 * hello_syscall.c
 *
 * 표준 라이브러리(printf) 대신 write(2) 시스템 콜을 직접 호출해
 * "응용 프로그램 -> 커널" 경로가 어떻게 생겼는지 보여주는 예제.
 *
 * 빌드:  gcc -Wall -O2 hello_syscall.c -o hello_syscall
 * 실행:  ./hello_syscall
 * 추적:  strace ./hello_syscall   (시스템 콜 호출 흐름 확인)
 */

#include <unistd.h>     /* write, getpid */
#include <sys/types.h>
#include <stdio.h>      /* snprintf */

int main(void)
{
    const char *msg = "Hello from write(2) syscall!\n";

    /* fd=1 은 표준 출력(stdout). 라이브러리 버퍼링을 거치지 않고 커널로 직행. */
    ssize_t n;
    n = write(1, msg, 29);
    if (n < 0) return 1;

    char buf[64];
    int len = snprintf(buf, sizeof(buf), "my pid = %d\n", getpid());
    n = write(1, buf, len);
    if (n < 0) return 1;

    return 0;
}
