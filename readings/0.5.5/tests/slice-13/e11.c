#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
static volatile int seen;
static int child(void* p) { seen = *(int*)p + 1; return 3; }
int main(void) {
  int arg = 6, st = 0;
  char* stack = (char*)malloc(65536);
  int pid = clone(child, stack + 65536, CLONE_VM | SIGCHLD, &arg);
  if (pid < 0) {
    printf("failed, EINVAL %d\n", errno == EINVAL);
    return 0;
  }
  waitpid(pid, &st, 0);
  printf("exit %d, shared memory %d\n", WEXITSTATUS(st), seen);
}
