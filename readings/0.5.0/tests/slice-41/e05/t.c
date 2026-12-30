void shift(unsigned char *restrict d, const unsigned char *restrict a, long n) {
    for (long i = 0; i < n; ++i) d[i] = a[i] >> 3;
}
