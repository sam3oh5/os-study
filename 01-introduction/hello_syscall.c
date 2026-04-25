/*
 * hello_syscall.c
 * ----------------------------------------------------------------------
 * 목적: "라이브러리 함수(printf)" vs "시스템 콜(write)" 의 차이를 본다.
 *
 * 파이썬 비유:
 *     print("hi")            ← 표준 라이브러리. 내부에서 sys.stdout.write 호출
 *     os.write(1, b"hi\n")   ← OS 와 직접 대화 (시스템 콜)
 * C 의 write(2) 는 위 os.write 와 같은 레벨의 호출이다.
 *
 * 빌드:  gcc -Wall -O2 hello_syscall.c -o hello_syscall
 * 실행:  ./hello_syscall
 * 추적:  strace ./hello_syscall   (어떤 시스템 콜이 호출되는지 한 줄씩 보임)
 * ----------------------------------------------------------------------
 */

#include <unistd.h>     /* write(), getpid() 선언이 들어있음 */
#include <stdio.h>      /* snprintf() : 문자열을 버퍼에 포맷팅 */

int main(void)
{
    /* C 의 문자열은 끝에 자동으로 '\0' 이 붙는 char 배열.
     * 길이는 따로 알려줘야 한다 (29 = "Hello..." 의 바이트 수). */
    const char *msg = "Hello from write(2) syscall!\n";

    /* write(fd, buf, n) :
     *   fd  - 파일 디스크립터. 1 = 표준출력(stdout), 2 = 표준에러(stderr)
     *   buf - 보낼 바이트들의 시작 주소
     *   n   - 보낼 바이트 수
     * 파이썬으로 치면:  os.write(1, b"Hello...\n")
     *
     * printf 와 달리 라이브러리 버퍼링을 거치지 않고 곧장 커널로 간다.
     */
    ssize_t n;
    n = write(1, msg, 29);
    if (n < 0) return 1;            /* 음수면 에러 (파이썬이라면 OSError) */

    /* getpid() : 지금 이 프로세스의 ID 를 돌려줌. 파이썬 os.getpid() 와 동일.
     * snprintf 는 파이썬의 f-string 처럼 문자열을 만들어 buf 에 채워 넣는다.
     *   "%d" = 정수 자리, getpid() 결과가 거기로 들어감. */
    char buf[64];
    int len = snprintf(buf, sizeof(buf), "my pid = %d\n", getpid());

    n = write(1, buf, len);
    if (n < 0) return 1;

    return 0;     /* 0 = 정상 종료 (셸 변수 $? 가 0 이 됨) */
}
