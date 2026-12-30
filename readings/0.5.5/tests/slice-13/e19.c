#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
int main(void) {
  wchar_t w = L'x';
  int a = mblen("", 0);
  int b = mbtowc(&w, "", 0);
  printf("%d %d %d\n", a, b, (int)w);
}
