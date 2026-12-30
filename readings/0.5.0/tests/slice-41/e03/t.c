void pick(unsigned char *restrict d, const unsigned char *restrict a, const unsigned char *restrict b, long n) {
    for (long i = 0; i < n; ++i) { int x = a[i], y = b[i]; d[i] = x > y ? 9 : y; }
}
void mark(short *restrict d, const unsigned short *restrict a, const unsigned short *restrict b, long n) {
    for (long i = 0; i < n; ++i) { int x = a[i], y = b[i]; d[i] = x < y ? 3 : 5; }
}
