#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
volatile int v;
__attribute__((noinline)) void step(void) { v = v + 1; }
int main(void) {
  for (int i = 0; i < 12345; i++) step();
  pid_t c = fork();
  if (c == 0) exit(0);
  int st;
  waitpid(c, &st, 0);
  printf("%d\n", v);
  return 0;
}
