#include <stdio.h>
#include <unistd.h>
int main(void) {
  FILE* w = fopen("a.txt", "w");
  fputs("first\nsecond\n", w);
  fclose(w);
  FILE* f = fopen("a.txt", "r");
  char path[64], line[64];
  snprintf(path, sizeof path, "/proc/self/fd/%d", fileno(f));
  int before = fileno(f);
  FILE* g = freopen(path, "r", f);
  if (!g) { puts("freopen failed"); return 1; }
  printf("same fd %d, %s", before == fileno(g), fgets(line, sizeof line, g));
}
