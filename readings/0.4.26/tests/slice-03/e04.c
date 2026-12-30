#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static long reads(void) {
  char b[512]; long n = -1;
  FILE *f = fopen("/proc/self/io", "r");
  if (!f) return -1;
  while (fgets(b, sizeof b, f)) if (!strncmp(b, "syscr:", 6)) n = atol(b + 6);
  fclose(f);
  return n;
}
int main(void) {
  enum { N = 8 << 20 };
  char *p = (char *)malloc(N);
  FILE *f = tmpfile();
  if (!f || !p) return 2;
  memset(p, 'a', N);
  if (fwrite(p, 1, N, f) != N) return 3;
  rewind(f);
  long before = reads();
  size_t got = fread(p, 1, N, f);
  long after = reads();
  if (before < 0) return 4;
  printf("%d %s\n", got == N, after - before < 20 ? "few reads" : "many reads");
  return 0;
}
