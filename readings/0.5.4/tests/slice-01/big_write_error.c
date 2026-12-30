#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
static char big[100001];
int main(void) {
    memset(big, 'x', 100000);
    int fd = open("/dev/full", O_WRONLY);
    if (fd < 0) { fprintf(stderr, "no /dev/full\n"); return 9; }
    dup2(fd, 1);
    printf("%s", big);
    int e = ferror(stdout) != 0;
    fprintf(stderr, "ferror %d\n", e);
    return e ? 3 : 4;
}
