#include <limits.h>
#include <stdio.h>
__attribute__((noinline)) int sum(int x, const int* in) {
    int a[8];
    for (int k = 0; k < 8; ++k) a[k] = in[k];
    if (x > 8) return 0;
    int r = 0;
    for (int i = (int)((unsigned)x - 1u); i >= 0; --i) {
        if (i > 100) return -1;
        r += a[i];
    }
    return r;
}
int main(void) {
    int in[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    printf("%d %d\n", sum(3, in), sum(INT_MIN, in));
    return 0;
}
