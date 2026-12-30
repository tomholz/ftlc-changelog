#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
int main(void) {
    int fd = open("file", O_CREAT | O_RDWR, 0600);
    int r = fchmodat(fd, "", 0640, AT_EMPTY_PATH), e = r ? errno : 0;
    struct stat st;
    fstat(fd, &st);
    printf("%d %d %o\n", r, e, (unsigned)st.st_mode & 0777);
    return 0;
}
