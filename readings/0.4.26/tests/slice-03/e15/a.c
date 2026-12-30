void f(float *restrict d, const float *restrict a, const float *restrict b, long n) {
  for (long i = 0; i < n; ++i) d[i] = a[i] * b[i] + 1.0f;
}
