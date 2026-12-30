__attribute__((noinline)) void cmul(double* d, const double* a, const double* b, long n) {
    for (long i = 0; i < n; ++i) {
        double x = a[2*i], y = a[2*i+1], u = b[2*i], v = b[2*i+1];
        d[2*i] = x * u - y * v; d[2*i+1] = x * v + y * u;
    }
}
__attribute__((noinline)) void cmulf(float* d, const float* a, const float* b, long n) {
    for (long i = 0; i < n; ++i) {
        float x = a[2*i], y = a[2*i+1], u = b[2*i], v = b[2*i+1];
        d[2*i] = x * u - y * v; d[2*i+1] = x * v + y * u;
    }
}
__attribute__((noinline)) void scale4(float* d, const float* a, float p, float q, long n) {
    for (long i = 0; i < n; ++i) {
        d[4*i] = a[4*i] * p + q; d[4*i+1] = a[4*i+1] * p + q; d[4*i+2] = a[4*i+2] * p + q; d[4*i+3] = a[4*i+3] * q + p;
    }
}
__attribute__((noinline)) void butterfly(double* d, const double* a, long n) {
    for (long i = 0; i < n; ++i) { d[2*i] = a[2*i] + a[2*i+1]; d[2*i+1] = a[2*i] - a[2*i+1]; }
}
