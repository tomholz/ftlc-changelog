#include <stdio.h>
#include <unistd.h>
int main(void) {
  printf("%ld\n", sysconf(_SC_THREAD_STACK_MIN) > 0 ? 1L : 0L);
  return 0;
}
