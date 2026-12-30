#define _GNU_SOURCE
#include <errno.h>
#include <poll.h>
#include <sched.h>
#include <stdio.h>
#include <sys/prctl.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>
#include <regex.h>
#include <signal.h>
int main(void) {
    printf("%d %d %d %d %d %d %d\n", (int)SYS_getcpu, (int)__NR_getcpu, (int)SYS_waitid, (int)SYS_pidfd_send_signal, (int)__NR_clone, (int)__NR_futex, EDQUOT);
    printf("%d %d %d %d %lu\n", POLLRDHUP, PR_SET_CHILD_SUBREAPER, PR_GET_CHILD_SUBREAPER, PR_SET_PTRACER, (unsigned long)PR_SET_PTRACER_ANY);
    printf("%d %d %d %d\n", _SC_GETGR_R_SIZE_MAX, _SC_GETPW_R_SIZE_MAX, _SC_SYMLOOP_MAX, RE_DUP_MAX);
    printf("%d %d %d %d %d %d %d %d %d\n", WSTOPPED, WEXITED, WNOWAIT, CLD_EXITED, CLD_KILLED, CLD_DUMPED, CLD_TRAPPED, CLD_STOPPED, CLD_CONTINUED);
    printf("%d %d %d\n", CLONE_VM, CLONE_PIDFD, CLONE_VFORK);
    return 0;
}
