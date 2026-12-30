void f(double *restrict a, const double *restrict b, double c, double x) {
    a[0] = c;
    for (int i = 0; i < 4096; i++) a[i] = b[i] * x + c;
}
