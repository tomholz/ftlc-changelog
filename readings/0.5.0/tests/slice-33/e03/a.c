/* Groups of floating-point values: complex products and 2x2 matrix times vector. */
#include <stdio.h>
#include <string.h>
#define N __attribute__((noinline))
N void f_cmul(double *restrict d, const double *restrict a, const double *restrict b, long n) {
    for (long i = 0; i < n; i++) {
        d[2*i] = a[2*i] * b[2*i] - a[2*i+1] * b[2*i+1];
        d[2*i+1] = a[2*i] * b[2*i+1] + a[2*i+1] * b[2*i];
    }
}
N void f_mat2(float *restrict d, const float *restrict v, float p, float q, float r, float t, long n) {
    for (long i = 0; i < n; i++) {
        d[2*i] = p * v[2*i] + q * v[2*i+1];
        d[2*i+1] = r * v[2*i] + t * v[2*i+1];
    }
}
static double a[256], b[256], d[256];
static float v[256], w[256];
int main(void) {
    for (int i = 0; i < 256; i++) a[i] = i % 17 - 8, b[i] = i % 13 - 5, v[i] = (float)(i % 19 - 9);
    static const long len[] = {0, 1, 7, 33, 128};
    for (int k = 0; k < 5; k++) {
        memset(d, 0, sizeof d); memset(w, 0, sizeof w);
        f_cmul(d, a, b, len[k]); f_mat2(w, v, 2, 3, -1, 5, len[k]);
        double x = 0, y = 0;
        for (int i = 0; i < 256; i++) x += d[i] * (i + 1), y += w[i] * (i + 1);
        printf("%.0f %.0f\n", x, y);
    }
    return 0;
}
