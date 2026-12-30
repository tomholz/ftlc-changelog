void average(unsigned char *restrict d, const unsigned char *restrict a, const unsigned char *restrict b, long n) {
    for (long i = 0; i < n; i++) d[i] = (unsigned char)((a[i] + b[i] + 1) >> 1);
}
