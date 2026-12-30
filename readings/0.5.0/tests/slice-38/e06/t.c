#include <stdio.h>
#include <string.h>
volatile unsigned long two = 2;
__attribute__((noinline)) void copy(char *d, const char *s, unsigned long n) {
    for (unsigned long i = 0; i < n; i++) d[i] = s[i];
}
int main(void) {
    char a[32] = "abcdefghijklmnopqrstuvwxyz", b[32];
    memset(b, 0, two * 16);
    memmove(a + two, a, two * 8);
    copy(b, a, two * 3);
    puts(b);
}
