/*
 * fork_demo.c
 * ----------------------------------------------------------------------
 * 목적: fork() 한 번 호출로 부모/자식 두 프로세스가 갈라지는 모습을 본다.
 *
 * 핵심 개념:
 *   - fork() 는 "이 시점부터 너 자신을 똑같이 하나 더 만들어라" 라는 뜻.
 *   - 호출 후 한 번 들어간 함수가 두 프로세스 양쪽에서 "동시에 두 번" 리턴한다.
 *     · 부모에는 fork() 가 자식의 PID 를 돌려줌
 *     · 자식에는 fork() 가 0 을 돌려줌
 *   - 이걸로 if 분기를 태워 두 프로세스가 서로 다른 코드를 실행하게 만든다.
 *
 * 파이썬 비유:
 *   pid = os.fork()
 *   if pid == 0:
 *       # 자식
 *   else:
 *       # 부모, pid 는 자식 PID
 *
 * 빌드: gcc -Wall fork_demo.c -o fork_demo
 * 실행: ./fork_demo
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>      /* fork(), getpid(), getppid() */
#include <sys/wait.h>    /* waitpid() */

int main(void)
{
    printf("[parent] before fork, pid=%d\n", getpid());

    /* pid_t 는 그냥 정수 타입 (프로세스 ID 전용 별칭). */
    pid_t pid = fork();

    if (pid < 0) {
        /* fork 실패: 시스템 자원 부족 등. 거의 안 일어남. */
        perror("fork");      /* perror = 직전 에러 메시지를 stderr 로 출력 */
        return 1;
    }

    if (pid == 0) {
        /* ===== 자식 프로세스에서만 실행되는 분기 ===== */
        printf("[child]  pid=%d, parent=%d\n", getpid(), getppid());
    } else {
        /* ===== 부모 프로세스에서만 실행되는 분기 ===== */
        int status;
        printf("[parent] forked child pid=%d, my pid=%d\n", pid, getpid());

        /* waitpid(자식pid, &status, 0):
         *   자식이 끝날 때까지 부모가 대기. 안 부르면 자식이 좀비(zombie) 가 됨.
         *   &status 는 "status 변수의 주소" -> 함수가 그 주소에 결과를 써준다.
         *   파이썬 비유: pid, status = os.waitpid(pid, 0)
         */
        waitpid(pid, &status, 0);

        /* WIFEXITED / WEXITSTATUS 는 매크로(함수 비슷한 치환).
         * status 비트필드를 풀어서 "정상 종료였나? 그럼 종료코드는?" 확인. */
        if (WIFEXITED(status))
            printf("[parent] child exited with %d\n", WEXITSTATUS(status));
    }

    return 0;
}
