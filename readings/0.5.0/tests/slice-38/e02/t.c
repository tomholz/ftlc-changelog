#include <fenv.h>
#include <stdio.h>
#include <math.h>
__attribute__((noinline)) int count(const int *a, int n, double x, double y, int *b) {
    int r = 0;
    for (int i = 0; i < n; i++)
        if (a[i]) {
            if (x < y) { b[i] = i * 3; r += a[i] * 5; b[0] ^= r; }
            else { b[i] = a[i] - 7; r ^= i; b[1] += r; }
        }
    return r;
}
int main(void) {
    int a[8] = {0}, b[8] = {0};
    volatile double q = NAN;
    feclearexcept(FE_ALL_EXCEPT);
    int r = count(a, 8, q, 1.0, b);
    printf("%d invalid=%d\n", r, fetestexcept(FE_INVALID) != 0);
}
