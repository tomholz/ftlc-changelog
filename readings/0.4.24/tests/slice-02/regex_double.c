#include <regex.h>
#include <stdio.h>
/* One repetition directly after another in basic and extended expressions. */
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
    t("a**", "aaa", 0);
    t("a\\{1\\}*", "aaa", 0);
    t("a*\\{2\\}", "aaa", 0);
    t("a**", "aaa", REG_EXTENDED);
    t("a{1}{2}", "aaa", REG_EXTENDED);
    t("a+?", "aaa", REG_EXTENDED);
}
