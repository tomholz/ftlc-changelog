#include <regex.h>
#include <stdio.h>
/* Repeat counts in braces: which ones are refused, and with which error. */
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
    t("a{2,1}", "aa", REG_EXTENDED);
    t("a{1", "a", REG_EXTENDED);
    t("a{x}", "a", REG_EXTENDED);
    t("a{40000}", "a", REG_EXTENDED);
    t("a\\{2,1\\}", "aa", 0);
    t("a\\{1", "a", 0);
    t("a{,2}", "aaa", REG_EXTENDED);
    t("a\\{,2\\}", "aaa", 0);
}
