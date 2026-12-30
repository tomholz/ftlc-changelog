#include <stdio.h>
#include <string.h>
int main(void) {
  char b[32] = "";
  FILE* f = tmpfile();
  if (!f) return 1;
  fputs("hello", f);
  fflush(f);
  FILE* g = freopen(NULL, "w+", f);
  if (!g) return 2;
  fputs("xy", g);
  rewind(g);
  fread(b, 1, sizeof b - 1, g);
  puts(b);
  return 0;
}
