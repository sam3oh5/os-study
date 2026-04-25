/*
 * fork_demo.c
 *
 * fork() 호출 한 번으로 부모/자식 두 프로세스가 갈라지는 모습을 보여줌.
 * 자식은 exec 없이 그대로 코드를 이어 실행한다.
 *
 * 빌드: gcc -Wall fork_demo.c -o fork_demo
 * 실행: ./fork_demo
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    printf("[parent] before fork, pid=%d\n", getpid());

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* 자식 프로세스 */
        printf("[child]  pid=%d, parent=%d\n", getpid(), getppid());
    } else {
        /* 부모 프로세스 */
        int status;
        printf("[parent] forked child pid=%d, my pid=%d\n", pid, getpid());
        waitpid(pid, &status, 0);   /* 좀비 방지 */
        if (WIFEXITED(status))
            printf("[parent] child exited with %d\n", WEXITSTATUS(status));
    }

    return 0;
}
