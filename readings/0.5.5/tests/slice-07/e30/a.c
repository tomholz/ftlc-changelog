void pick(int* restrict a, const int* restrict b, const unsigned char* restrict m, int n) {
    for (int i = 0; i < n; ++i) if (m[i]) a[i] = b[i] + 3;
}
void pick2(int* restrict a, const short* restrict m, int n) {
    for (int i = 0; i < n; ++i) if (m[i] > 4) a[i] = a[i] * 3;
}
