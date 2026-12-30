#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
int main(void) {
  size_t n = 8 << 20;
  char* p = (char*)malloc(n);
  memset(p, 7, n);
  char* mid = (char*)(((uintptr_t)p + n / 2) & ~(uintptr_t)4095);
  if (madvise(mid, 65536, MADV_DONTFORK)) puts("madvise failed");
  errno = 0;
  char* q = (char*)realloc(p, 2 * n);
  printf("realloc succeeded: %d, errno %d\n", q != 0, errno);
  if (q) {
    int ok = 1;
    for (size_t i = 0; i < n; i++) ok &= q[i] == 7;
    printf("contents kept: %d\n", ok);
  }
}
