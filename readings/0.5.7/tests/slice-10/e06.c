#include <errno.h>
#include <locale.h>
#include <stdio.h>
#include <unistd.h>
#include <wchar.h>
int main(void) {
  int p[2];
  if (!setlocale(LC_ALL, "C.UTF-8") || pipe(p)) return 1;
  write(p[1], "a\xc3", 2);
  close(p[1]);
  FILE* f = fdopen(p[0], "r");
  wint_t a = fgetwc(f);
  errno = 0;
  wint_t b = fgetwc(f);
  printf("%d %d %d %d\n", (int)a, b == WEOF, errno == EILSEQ, ferror(f) != 0);
  return 0;
}
