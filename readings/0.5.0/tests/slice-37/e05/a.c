/* A switch in which one value, not the first, makes up most of the executions. */
#include <stdio.h>
int a, b, c, d, e;
__attribute__((noinline)) void f(int k) {
    switch (k) {
        case 100: a++; break;
        case 2000: b += 2; break;
        case 30000: c += 3; break;
        case 400000: d += 4; break;
        case 5000000: e += 5; break;
    }
}
int main(void) {
    static const int v[5] = {100, 2000, 30000, 400000, 5000000};
    for (int i = 0; i < 10000; i++) f(i % 20 < 9 ? 400000 : v[i % 5]);
    printf("%d %d %d %d %d\n", a, b, c, d, e);
}
