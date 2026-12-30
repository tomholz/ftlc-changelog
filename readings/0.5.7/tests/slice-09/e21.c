#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
int main(void) {
  int p[2];
  if (pipe(p)) return 1;
  write(p[1], "ab", 2);
  close(p[1]);
  dup2(p[0], 0);
  while (getchar() != EOF) {}
  int a = feof(stdin) != 0;
  ungetc('x', stdin);
  int b = feof(stdin) != 0;
  int c = getchar();
  int d = feof(stdin) != 0;
  printf("%d %d %c %d\n", a, b, c, d);
  return 0;
}
