// Weighted mean of two byte arrays.
void blend(unsigned char* __restrict d, const unsigned char* __restrict a, const unsigned char* __restrict b, long n) {
    for (long i = 0; i < n; ++i) d[i] = (unsigned char)((a[i] * 3 + b[i] * 5) >> 3);
}
