#include <stdio.h>
#include <sys/mman.h>
int main(void) {
  char* m = (char*)mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  mprotect(m + 4096, 4096, PROT_NONE);
  char* volatile f = m + 4094;
  f[0] = '%'; f[1] = 0;
  int x = 0;
  printf("%d\n", sscanf("5", f, &x));
}
