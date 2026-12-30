#define _GNU_SOURCE
#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
int main(void) {
  locale_t l = newlocale(LC_ALL_MASK, "C", (locale_t)0);
  char out[8];
  printf("%d%d%d%d%d%d", !!isalnum_l('a', l), !!isalpha_l('1', l), !!isblank_l(' ', l), !!iscntrl_l('\n', l), !!isdigit_l('7', l), !!isgraph_l(' ', l));
  printf("%d%d%d%d%d%d\n", !!islower_l('a', l), !!isprint_l('a', l), !!ispunct_l('!', l), !!isspace_l('x', l), !!isupper_l('A', l), !!isxdigit_l('f', l));
  printf("%c%c %d %d %d %lu %s\n", tolower_l('Q', l), toupper_l('q', l), strcoll_l("a", "a", l), strcasecmp_l("Ab", "aB", l),
         strncasecmp_l("Abx", "aBy", 2, l), (unsigned long)strxfrm_l(out, "abc", sizeof out, l), strerror_l(2, l));
}
