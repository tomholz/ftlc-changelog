// Stores 32-bit numbers as 16-bit numbers, limited to the range of short.
void limit(short* __restrict d, const int* __restrict a, long n) {
    for (long i = 0; i < n; ++i) d[i] = a[i] > 32767 ? 32767 : a[i] < -32768 ? -32768 : a[i];
}
