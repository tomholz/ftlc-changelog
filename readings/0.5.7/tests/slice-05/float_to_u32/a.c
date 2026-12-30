void f(unsigned* restrict o, const float* a, long n) {
  for (long i = 0; i < n; i++) o[i] = (unsigned)a[i];
}
