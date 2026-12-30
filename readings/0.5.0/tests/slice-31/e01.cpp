#include <cstdio>
__attribute__((noinline)) double run(const double *p, const double *q, const double *x, int n, double *out) {
    double a = out[0], b = out[1], s = 1;
    for (int i = 0; i < n; ++i) {
        double v = x[i];
        double a1 = a + p[2 * i], b1 = b + p[2 * i + 1];
        double a2 = a * q[2 * i], b2 = b * q[2 * i + 1];
        if (v > s) { a = a1; b = b1; s = s + v; }
        else { a = a2; b = b2; s = s * v; }
    }
    out[0] = a;
    out[1] = b;
    return s;
}
int main(int argc, char **argv) {
    static double p[4096], q[4096], x[2048];
    int n = argc * 8;
    double o[2] = {double(argc), 2};
    for (int i = 0; i < 2 * n; ++i) p[i] = i + argc, q[i] = 2 + i % 2;
    for (int i = 0; i < n; ++i) x[i] = i % 2 ? 0.5 : 5 + i * argc;
    double s = run(p, q, x, n, o);
    printf("%g %g %g\n", o[0], o[1], s);
}
