// A 64-bit sum of products of 16-bit numbers.
long dot(const short* a, const short* b, long n) {
    long s = 0;
    for (long i = 0; i < n; ++i) s += a[i] * b[i];
    return s;
}
