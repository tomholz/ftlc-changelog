#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static long resident(void) {
  long a = 0, b = 0;
  FILE *f = fopen("/proc/self/statm", "r");
  if (!f || fscanf(f, "%ld %ld", &a, &b) != 2) return -1;
  fclose(f);
  return b * sysconf(_SC_PAGESIZE) >> 20;
}
int main(void) {
  size_t n = 60u << 20, bad = 0;
  char *p = (char *)malloc(n);
  memset(p, 7, n);
  __asm__ volatile("" : : "r"(p) : "memory");
  free(p);
  char *q = (char *)calloc(n, 1);
  __asm__ volatile("" : : "r"(q) : "memory");
  long r = resident();
  for (size_t i = 0; i < n; ++i) bad += q[i] != 0;
  printf("resident after calloc below 30 MB: %d, nonzero bytes: %zu\n", r >= 0 && r < 30, bad);
  free(q);
}
