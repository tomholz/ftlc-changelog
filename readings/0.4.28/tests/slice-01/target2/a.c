__attribute__((__target__("avx2"))) void add(int* restrict a, const int* restrict b) {
  for (int i = 0; i < 1024; ++i) a[i] += b[i];
}
