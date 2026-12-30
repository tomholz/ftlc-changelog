#include <regex.h>
#include <stdio.h>
/* Repetition operators at the start of a basic expression, after an anchor, and doubled. */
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
    t("\\+a", "+a", 0);
    t("\\?a", "?a", 0);
    t("a*\\?", "aa", 0);
    t("a\\+\\?b", "b", 0);
    t("^*a", "*a", 0);
    t("\\(*a\\)", "*a", 0);
    t("$*", "a", REG_EXTENDED);
    t("\\<*a", "*a", 0);
    t("\\(^a\\)", "a", 0);
}
