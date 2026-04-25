/*
 * io_multiplex_demo.c
 * ----------------------------------------------------------------------
 * 목적: select() 로 fd 하나(여기선 stdin) 에 데이터가 도착했는지
 *       타임아웃과 함께 감시하는 I/O 다중화 패턴.
 *
 *   "여러 fd 중 어떤 게 읽기 가능해질 때까지 한 스레드에서 기다리기"
 *   - 프로세스/스레드 안 만들고 한 스레드로 여러 입력 처리할 때 쓴다.
 *   - 같은 아이디어의 더 빠른 변형: poll, epoll(linux), kqueue(BSD/Mac).
 *
 *   파이썬 비유:
 *     import selectors
 *     sel = selectors.DefaultSelector()
 *     sel.register(sys.stdin, selectors.EVENT_READ)
 *     events = sel.select(timeout=5)
 *
 * 사용법:
 *   ./io_multiplex_demo  로 실행한 뒤
 *     - 5초 안에 입력하면 그 줄을 읽어 출력
 *     - 5초 동안 입력 없으면 "[timeout]" 출력 후 다시 대기
 *     - "exit" 입력 시 종료
 *
 * 빌드: gcc -Wall -O2 io_multiplex_demo.c -o io_multiplex_demo
 * 실행: ./io_multiplex_demo
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>      /* select(), fd_set, FD_* 매크로 */

int main(void)
{
    puts("type something within 5s (or 'exit' to quit)...");

    while (1) {
        /* fd_set 은 "감시할 fd 들의 집합" 을 표현하는 비트맵.
         *   - FD_ZERO : 비운다
         *   - FD_SET  : 특정 fd 를 켠다
         *   - FD_ISSET: 그 fd 가 깃발 섰는지(이벤트 발생) 검사
         *
         * select 가 리턴할 때 "준비된 fd 만 켜진 채로" 수정해서 돌려주므로
         * 매 반복마다 다시 채워줘야 한다. */
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(STDIN_FILENO, &rfds);     /* STDIN_FILENO = 0 */

        /* 타임아웃은 초+마이크로초 한 쌍으로 지정 */
        struct timeval tv = { .tv_sec = 5, .tv_usec = 0 };

        /* select(nfds, readfds, writefds, exceptfds, timeout):
         *   nfds = 감시할 fd 중 가장 큰 번호 + 1
         *   반환값:
         *      > 0 : 준비된 fd 개수
         *      == 0: 타임아웃
         *      < 0 : 에러
         */
        int ret = select(STDIN_FILENO + 1, &rfds, NULL, NULL, &tv);
        if (ret < 0) { perror("select"); return 1; }

        if (ret == 0) {
            puts("[timeout] no input for 5s");
            continue;
        }

        /* 이벤트가 stdin 에서 났는지 확인 (지금은 stdin 만 등록했으니 항상 참) */
        if (FD_ISSET(STDIN_FILENO, &rfds)) {
            char line[128];
            ssize_t n = read(STDIN_FILENO, line, sizeof(line) - 1);
            if (n <= 0) break;             /* 0 이면 EOF (Ctrl+D) */
            line[n] = '\0';                /* C 문자열로 쓰려고 끝에 '\0' 추가 */

            /* strncmp(a, b, k): a 와 b 의 앞 k글자 비교. 0 이면 같음.
             * 파이썬: line.startswith("exit") 와 같은 의도. */
            if (strncmp(line, "exit", 4) == 0) break;
            printf("[got %zd bytes] %s", n, line);
        }
    }
    puts("bye");
    return 0;
}
