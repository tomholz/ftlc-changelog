#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <stdio.h>
#include <string.h>
#include <sys/sendfile.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <sys/xattr.h>
#include <unistd.h>
int main(void) {
    int a = open("a", O_CREAT | O_RDWR, 0600), b = open("b", O_CREAT | O_RDWR, 0600);
    struct iovec v = {(char*)"hello", 5};
    long w = pwritev2(a, &v, 1, 0, 0);
    long c = copy_file_range(a, 0, b, 0, 5, 0);
    char t[8] = {0};
    struct iovec u = {t, 5};
    long r = preadv2(a, &u, 1, 0, 0);
    errno = 0;
    long x = getxattr("a", "user.none", t, 0);
    int xe = x < 0 && errno != 0;
    int pid = fork();
    if (!pid) _exit(4);
    siginfo_t si;
    memset(&si, 0, sizeof si);
    int wr = waitid(P_PID, pid, &si, WEXITED);
    printf("%ld %ld %ld %s %d %d %d %d\n", w, c >= 0 ? 5L : -5L, r, t, xe, wr, si.si_status, unshare(0));
    (void)setns, (void)settimeofday, (void)sendfile64, (void)listxattr, (void)removexattr, (void)setxattr;
    return 0;
}
