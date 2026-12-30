#define _XOPEN_SOURCE 700
#include <locale.h>
#include <stdio.h>
#include <wchar.h>

int main(void) {
  /* letter, CJK ideograph, Hangul syllable, fullwidth A, emoji, combining acute accent, zero width space */
  static const wchar_t c[] = {L'a', 0x4e2d, 0xac00, 0xff21, 0x1f600, 0x0301, 0x200b};
  static const wchar_t s[] = {0x4e2d, L'a', 0x0301, 0};
  if (!setlocale(LC_ALL, "C.UTF-8")) return 2;
  for (unsigned i = 0; i < sizeof c / sizeof *c; i++) printf("%d ", wcwidth(c[i]));
  printf("| %d\n", wcswidth(s, 3));
  return 0;
}
