#include <stdio.h>
#include <limits.h>
__attribute__((noinline)) int f(const int* p, int b, int key) {
    int n = 0, i = b;
    do {
        n++;
        if (p[(unsigned)i & 7] == key) break;
        i = (int)((unsigned)i + 1u);
    } while (i < (int)((unsigned)b + 4u));
    return n;
}
__attribute__((noinline)) int g(const int* p, int b, int key) {
    int n = 0;
    for (int i = b; i < (int)((unsigned)b + 4u); i = (int)((unsigned)i + 1u)) {
        if (p[(unsigned)i & 7] == key) return n + 100;
        n++;
    }
    return n;
}
int main(void) {
    int a[8] = {0};
    printf("%d %d %d %d\n", f(a, 0, 1), f(a, INT_MAX - 1, 1), g(a, 0, 1), g(a, INT_MAX - 1, 1));
}
