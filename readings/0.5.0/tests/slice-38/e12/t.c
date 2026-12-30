void run(int *restrict a, const int *restrict b, long n, int mode) {
    for (long i = 0; i < n; i++) {
        if (mode) { a[i] = b[i] * 3; }
        else { a[i] += b[i]; a[i] ^= 5; }
    }
}
