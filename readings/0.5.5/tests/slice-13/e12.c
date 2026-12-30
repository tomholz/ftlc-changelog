#include <stdio.h>
int main(void) {
  char buf[4];
  FILE* f = fmemopen(buf, sizeof buf, "w");
  if (!f) return 1;
  fputs("abcdefgh", f);
  printf("%d\n", fclose(f));
  f = fmemopen(buf, sizeof buf, "w");
  fputs("ab", f);
  printf("%d\n", fclose(f));
}
