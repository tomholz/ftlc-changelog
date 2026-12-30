// The largest of n unsigned 64-bit numbers.
unsigned long largest(const unsigned long* a, long n) {
    unsigned long m = 0;
    for (long i = 0; i < n; ++i) m = a[i] > m ? a[i] : m;
    return m;
}
