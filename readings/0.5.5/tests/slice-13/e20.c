#define _GNU_SOURCE
#include <locale.h>
#include <stdio.h>
#include <wchar.h>
#include <wctype.h>
int main(void) {
  locale_t l = newlocale(LC_ALL_MASK, "C", (locale_t)0);
  printf("%d%d%d%d%d%d\n", !!iswalnum_l(L'1', l), !!iswalpha_l(L'1', l), !!iswblank_l(L' ', l), !!iswcntrl_l(L'\n', l), !!iswdigit_l(L'1', l), !!iswgraph_l(L' ', l));
  printf("%d%d%d%d%d%d\n", !!iswlower_l(L'a', l), !!iswprint_l(L'a', l), !!iswpunct_l(L',', l), !!iswspace_l(L' ', l), !!iswupper_l(L'a', l), !!iswxdigit_l(L'f', l));
  printf("%c %c\n", (int)towlower_l(L'A', l), (int)towupper_l(L'a', l));
  printf("%d %c\n", !!iswctype_l(L'a', wctype_l("alpha", l), l), (int)towctrans_l(L'a', wctrans_l("toupper", l), l));
}
