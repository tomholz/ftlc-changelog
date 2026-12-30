void f(int* restrict o, int* restrict p, const int* a, long n) {
  for (long i = 0; i < n; i++) {
    if (a[i] & 4) o[i] = a[i] * 5;
    else p[i] = a[i] - 9;
  }
}
