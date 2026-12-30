#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
volatile int v;
__attribute__((noinline)) void hit(void) { v = v + 1; }
int main(void) {
  for (int i = 0; i < 123457; i++) hit();
  int pid = fork();
  if (pid == 0) exit(0);
  waitpid(pid, 0, 0);
  return 0;
}
