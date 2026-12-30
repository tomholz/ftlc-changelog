#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main(void) {
    int keep = dup(1), fd = open("out.txt", O_CREAT | O_RDWR | O_TRUNC, 0600);
    printf("first\n");
    fflush(stdout);
    printf("second\n");
    fflush(stdout);
    int r = dup3(fd, 1, 0);
    printf("third\n");
    fflush(stdout);
    dup2(keep, 1);
    char b[100] = {0};
    lseek(fd, 0, SEEK_SET);
    read(fd, b, 99);
    errno = 0;
    int bad = dup3(fd, 50, 1);
    printf("%d [%s] %d %d\n", r, b, bad, errno);
    return 0;
}
