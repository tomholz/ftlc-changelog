void swap_rb(unsigned char *restrict d, const unsigned char *restrict s, long n) {
    for (long i = 0; i < n; i++) {
        d[4 * i] = s[4 * i + 2];
        d[4 * i + 1] = s[4 * i + 1];
        d[4 * i + 2] = s[4 * i];
        d[4 * i + 3] = 255;
    }
}
