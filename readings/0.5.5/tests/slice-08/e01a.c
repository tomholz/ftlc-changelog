#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
static char stack[65536] __attribute__((aligned(16)));
static int shared;
static int child(void* p) { *(int*)p = 42; return 7; }
int main(void) {
    int st = 0;
    errno = 0;
    int pid = clone(child, stack + sizeof stack, CLONE_VM | SIGCHLD, &shared);
    int e = errno;
    if (pid > 0) waitpid(pid, &st, 0);
    printf("%d %d %d %d\n", pid > 0, e, WEXITSTATUS(st), shared);
    shared = 0;
    pid = clone(child, stack + sizeof stack, SIGCHLD, &shared);
    if (pid > 0) waitpid(pid, &st, 0);
    printf("%d %d %d\n", pid > 0, WEXITSTATUS(st), shared);
    return 0;
}
