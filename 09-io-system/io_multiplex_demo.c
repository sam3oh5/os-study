/*
 * io_multiplex_demo.c
 *
 * select() 로 stdin 에 데이터가 오는지 5초 타임아웃과 함께 감시.
 * 데이터가 오면 한 줄 읽어 출력하고, 없으면 timeout 메시지 출력.
 * "exit" 입력 시 종료.
 *
 * 빌드: gcc -Wall -O2 io_multiplex_demo.c -o io_multiplex_demo
 * 실행: ./io_multiplex_demo
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>

int main(void)
{
    puts("type something within 5s (or 'exit' to quit)...");

    while (1) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);

        struct timeval tv = { .tv_sec = 5, .tv_usec = 0 };

        int ret = select(STDIN_FILENO + 1, &rfds, NULL, NULL, &tv);
        if (ret < 0) { perror("select"); return 1; }

        if (ret == 0) {
            puts("[timeout] no input for 5s");
            continue;
        }

        if (FD_ISSET(STDIN_FILENO, &rfds)) {
            char line[128];
            ssize_t n = read(STDIN_FILENO, line, sizeof(line) - 1);
            if (n <= 0) break;             /* EOF */
            line[n] = '\0';
            if (strncmp(line, "exit", 4) == 0) break;
            printf("[got %zd bytes] %s", n, line);
        }
    }
    puts("bye");
    return 0;
}
