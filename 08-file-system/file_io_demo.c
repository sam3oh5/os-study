/*
 * file_io_demo.c
 *
 * POSIX 파일 시스템 콜을 사용해
 *  1) 파일을 생성하고
 *  2) 데이터를 쓰고
 *  3) lseek 로 위치를 옮기고
 *  4) 다시 읽고
 *  5) fstat 으로 inode 메타데이터를 출력한다.
 *
 * 빌드: gcc -Wall -O2 file_io_demo.c -o file_io_demo
 * 실행: ./file_io_demo
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define PATH "demo.txt"

int main(void)
{
    int fd = open(PATH, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }

    const char *msg = "Hello, file system!\n";
    if (write(fd, msg, strlen(msg)) < 0) { perror("write"); return 1; }

    /* 파일 처음으로 되감기 */
    if (lseek(fd, 0, SEEK_SET) < 0) { perror("lseek"); return 1; }

    char buf[64] = {0};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) { perror("read"); return 1; }
    printf("read back (%zd bytes): %s", n, buf);

    struct stat st;
    if (fstat(fd, &st) < 0) { perror("fstat"); return 1; }
    printf("inode  : %lu\n", (unsigned long)st.st_ino);
    printf("mode   : %o\n",  st.st_mode & 0777);
    printf("size   : %lld bytes\n", (long long)st.st_size);
    printf("nlink  : %lu\n", (unsigned long)st.st_nlink);
    printf("uid/gid: %u/%u\n", st.st_uid, st.st_gid);
    printf("mtime  : %s",     ctime(&st.st_mtime));

    close(fd);
    /* unlink(PATH); */  /* 정리하고 싶으면 주석 해제 */
    return 0;
}
