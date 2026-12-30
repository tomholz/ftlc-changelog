// Exchanges the first and third byte of each group of four.
void swap_channels(unsigned char* __restrict d, const unsigned char* __restrict s, long n) {
    for (long i = 0; i < n; ++i) {
        d[4 * i] = s[4 * i + 2];
        d[4 * i + 1] = s[4 * i + 1];
        d[4 * i + 2] = s[4 * i];
        d[4 * i + 3] = s[4 * i + 3];
    }
}
