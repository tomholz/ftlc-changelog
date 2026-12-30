int f(const int *a, int n, int k) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    if (k) {
      if (i >= n) return -1;
      s += a[i];
    } else {
      if (i + 1 > n) return -2;
      s ^= a[i];
    }
  }
  return s;
}
