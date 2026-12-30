#include <langinfo.h>
#include <stdio.h>
int main(void) {
    printf("%s %s %s %s\n", nl_langinfo(ABDAY_1), nl_langinfo(DAY_7), nl_langinfo(ABMON_12), nl_langinfo(MON_5));
    printf("%s|%s|%s|%s|%s\n", nl_langinfo(AM_STR), nl_langinfo(D_T_FMT), nl_langinfo(D_FMT), nl_langinfo(T_FMT), nl_langinfo(T_FMT_AMPM));
}
