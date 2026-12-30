void ramp(int* restrict a, long s, long step, long m, int n) {
    for (int i = 0; i < n; ++i) { a[i] = (int)(s * m); s += step; }
}
void bits(int* restrict a, long m, int n) {
    for (long i = 0; i < n; ++i) a[i] = (int)(i ^ m);
}
