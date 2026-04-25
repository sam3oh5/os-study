/*
 * file_io_demo.c
 * ----------------------------------------------------------------------
 * 목적: POSIX 파일 시스템콜의 한 사이클을 직접 본다.
 *
 *   1) open  : 파일을 만들거나 연다 → "파일 디스크립터(fd)" 정수 반환
 *   2) write : fd 에 바이트를 쓴다
 *   3) lseek : 파일 안의 읽기/쓰기 위치(커서)를 옮긴다
 *   4) read  : 다시 읽는다
 *   5) fstat : 그 파일의 inode 메타데이터(크기, 권한, 시간 등) 조회
 *   6) close : fd 반납
 *
 *   파이썬 비유:
 *     fd = os.open("demo.txt", os.O_RDWR | os.O_CREAT | os.O_TRUNC, 0o644)
 *     os.write(fd, b"...")
 *     os.lseek(fd, 0, os.SEEK_SET)
 *     data = os.read(fd, 64)
 *     os.fstat(fd)
 *     os.close(fd)
 *
 * 빌드: gcc -Wall -O2 file_io_demo.c -o file_io_demo
 * 실행: ./file_io_demo
 * ----------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>      /* strlen */
#include <fcntl.h>       /* open, O_RDWR, O_CREAT, O_TRUNC */
#include <unistd.h>      /* read, write, lseek, close */
#include <sys/stat.h>    /* fstat, struct stat */
#include <time.h>        /* ctime */

#define PATH "demo.txt"

int main(void)
{
    /* open(경로, 플래그, 새 파일이면 권한):
     *   O_RDWR   - 읽기+쓰기
     *   O_CREAT  - 없으면 새로 만듦
     *   O_TRUNC  - 있으면 길이 0 으로 초기화
     *   0644     - 8진수. 파일주인=rw-, 그룹/기타=r--
     * 실패하면 -1 반환. */
    int fd = open(PATH, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }

    const char *msg = "Hello, file system!\n";
    /* strlen(msg) : 끝의 '\0' 빼고 문자 수. 파이썬 len(msg) 와 동일.
     * write 는 기록한 바이트 수를 돌려주고, 음수면 에러. */
    if (write(fd, msg, strlen(msg)) < 0) { perror("write"); return 1; }

    /* lseek(fd, 오프셋, 기준):
     *   SEEK_SET : 파일 처음 기준
     *   SEEK_CUR : 현재 위치 기준
     *   SEEK_END : 파일 끝 기준
     * 여기선 0번지로 되감기 (파이썬 f.seek(0)). */
    if (lseek(fd, 0, SEEK_SET) < 0) { perror("lseek"); return 1; }

    /* sizeof(buf) - 1 : 끝에 '\0' 둘 자리를 남겨둔다 (printf 안전).
     * read 는 실제로 읽은 바이트 수 반환. ssize_t = signed size 정수. */
    char buf[64] = {0};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) { perror("read"); return 1; }
    printf("read back (%zd bytes): %s", n, buf);

    /* fstat 는 파일 메타데이터를 struct stat 에 채운다.
     * 파이썬의 os.fstat(fd) 가 돌려주는 stat_result 와 대응. */
    struct stat st;
    if (fstat(fd, &st) < 0) { perror("fstat"); return 1; }

    /* %lu = unsigned long. 시스템에 따라 타입 폭이 달라서 캐스팅으로 안전하게 출력. */
    printf("inode  : %lu\n", (unsigned long)st.st_ino);
    printf("mode   : %o\n",  st.st_mode & 0777);     /* 권한만 8진수로 */
    printf("size   : %lld bytes\n", (long long)st.st_size);
    printf("nlink  : %lu\n", (unsigned long)st.st_nlink);  /* 하드 링크 개수 */
    printf("uid/gid: %u/%u\n", st.st_uid, st.st_gid);
    printf("mtime  : %s",     ctime(&st.st_mtime));   /* 마지막 수정 시각, 끝에 '\n' 포함 */

    close(fd);                /* fd 반납. 파이썬 os.close 와 동일. */
    /* unlink(PATH); */       /* 만든 파일까지 지우고 싶으면 주석 해제 */
    return 0;
}
