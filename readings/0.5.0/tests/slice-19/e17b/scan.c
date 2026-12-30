#include <stdio.h>
#include <string.h>
static char buf[1 << 20];
int main(void) {
    FILE *f = fopen("prof", "rb");
    if (!f) return puts("no profile"), 1;
    long n = (long)fread(buf, 1, sizeof buf, f);
    int once = 0, twice = 0;
    for (long i = 0; i + 8 <= n; ++i) {
        long long v;
        memcpy(&v, buf + i, 8);
        once |= v == 7919;
        twice |= v == 2 * 7919;
    }
    printf("counted once: %d, counted twice: %d\n", once, twice);
    return 0;
}
