void ramp(int* restrict a, long s, long step, int n) {
    for (int i = 0; i < n; ++i) { a[i] = (int)s; s += step; }
}
void add(int* restrict a, const long* restrict b, long k, int n) {
    long t = k;
    for (int i = 0; i < n; ++i) { a[i] += (int)(t + k); t += k; }
}
