#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/prctl.h>
#include <linux/input.h>
#include <linux/openat2.h>
int main(void) {
    printf("%d %d %d %d\n", RESOLVE_BENEATH, (int)SYS_openat2, SPLICE_F_MORE, EREMOTE);
    printf("%d %d %d %d\n", S_IREAD, EAI_SYSTEM, SI_TKILL, PR_TASK_PERF_EVENTS_ENABLE);
    printf("%d %d %d %d\n", BUS_USB, PIPE_BUF, (int)SYS_arch_prctl, (int)SYS_sched_getaffinity);
}
