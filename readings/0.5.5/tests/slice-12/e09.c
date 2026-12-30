#include <stdio.h>
#include <unistd.h>
int main(void) {
  FILE* f = fopen("data.tmp", "w+");
  fputs("abcdefghij", f);
  fflush(f);
  int s = fseek(f, 3, SEEK_SET);
  char c = '?';
  long at = (long)lseek(fileno(f), 0, SEEK_CUR);
  long n = read(fileno(f), &c, 1);
  printf("fseek=%d descriptor at %ld, read %ld '%c'\n", s, at, n, c);
}
