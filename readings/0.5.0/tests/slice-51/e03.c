#include <stdio.h>
#include <wchar.h>
int main(void) {
  wchar_t src[40], d[128];
  unsigned long h = 5381, n = 0;
  for (int len = 0; len < 30; len++) {
    for (int i = 0; i < len; i++) src[i] = L'a' + i % 26;
    src[len] = 0;
    for (int at = 0; at < 20; at++)
      for (int k = 0; k < 40; k++) {
        for (int i = 0; i < 128; i++) d[i] = L'#';
        for (int i = 0; i < at; i++) d[i] = L'0' + i % 10;
        d[at] = 0;
        n += wcsncat(d, src, k) == d;
        for (int i = 0; i < 128; i++) h = h * 33 + (unsigned long)d[i];
      }
  }
  wchar_t raw[3] = {L'x', L'y', L'z'};
  d[0] = 0;
  wcsncat(d, raw, 3);
  printf("%lu %lx %ls\n", n, h, d);
}
