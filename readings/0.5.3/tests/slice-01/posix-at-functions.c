#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/sendfile.h>
#include <sched.h>
#include <unistd.h>
static void n(long v) { printf("%ld ", v); }
int main(void) {
    struct stat st;
    n(mkdirat(AT_FDCWD, "dd", 0700));
    int d = open("dd", O_RDONLY | O_DIRECTORY);
    int f = openat(d, "x", O_CREAT | O_RDWR, 0600);
    struct iovec v[2] = {{"abc", 3}, {"de", 2}};
    n(pwritev(f, v, 2, 1));
    char b[4] = {0}; struct iovec r = {b, 3};
    n(preadv(f, &r, 1, 2)); printf("%s ", b);
    n(renameat(d, "x", d, "y")); n(renameat2(d, "y", d, "z", 1));
    n(fchmodat(d, "z", 0640, 0)); n(fstatat(d, "z", &st, 0)); printf("%o ", st.st_mode & 0777);
    n(mknodat(d, "fifo", S_IFIFO | 0600, 0)); n(mknod("dd/f2", S_IFIFO | 0600, 0));
    int p[2]; n(pipe(p)); off_t off = 1; off_t lo = 2;
    n(sendfile(p[1], f, &off, 2)); n(splice(f, &lo, p[1], 0, 2, 0)); n(vmsplice(p[1], v, 2, 0));
    uid_t a, e, s; gid_t g, h, i; struct sched_param sp;
    n(getresuid(&a, &e, &s)); n(getresgid(&g, &h, &i)); n(sched_getparam(0, &sp)); n(sched_setparam(0, &sp));
    n(close_range(p[0], p[1], 0)); n(write(p[1], "x", 1));
    puts("");
}
