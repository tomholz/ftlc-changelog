#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
static char stack[65536] __attribute__((aligned(16)));
static int parent_tid;
static int child(void* p) { return *(int*)p; }
int main(void) {
    int code = 9, st = 0;
    int pid = clone(child, stack + sizeof stack, CLONE_VFORK | CLONE_VM | CLONE_PARENT_SETTID | SIGCHLD, &code, &parent_tid);
    int same = pid > 0 && parent_tid == pid;
    if (pid > 0) waitpid(pid, &st, 0);
    errno = 0;
    int bad = clone(0, stack + sizeof stack, SIGCHLD, 0);
    printf("%d %d %d %d %d\n", pid > 0, same, WEXITSTATUS(st), bad, errno == EINVAL);
    return 0;
}
