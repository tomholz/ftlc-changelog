#include <regex.h>
#include <stdio.h>
/* Bracket expressions: reversed ranges, and ranges with REG_ICASE. */
static void t(const char* pat, const char* s, int flags) {
    regex_t re;
    regmatch_t m[1];
    int e = regcomp(&re, pat, flags);
    if (e) { printf("%s: compile error %d\n", pat, e); return; }
    int r = regexec(&re, s, 1, m, 0);
    if (r) printf("%s: no match\n", pat);
    else printf("%s: %d-%d\n", pat, (int)m[0].rm_so, (int)m[0].rm_eo);
    regfree(&re);
}
int main(void) {
    t("[z-a]", "b", REG_EXTENDED);
    t("[a-c-e]", "d", REG_EXTENDED);
    t("[[:digit:]-z]", "a", REG_EXTENDED);
    t("[Z-a]", "_", REG_EXTENDED | REG_ICASE);
    t("[Y-b]", "a", REG_EXTENDED | REG_ICASE);
    t("[a-c]", "B", REG_EXTENDED | REG_ICASE);
}
