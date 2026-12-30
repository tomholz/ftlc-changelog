#include <malloc.h>
#include <stdio.h>
int main(void) {
  printf("%d\n", mallopt(M_MMAP_THRESHOLD, 1 << 20));
  malloc_trim(0);
  return 0;
}
