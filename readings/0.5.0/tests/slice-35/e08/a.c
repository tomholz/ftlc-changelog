int f(const int a[static 4], const int *b, int n) {
  int s = 0;
  for (int i = 0; i < n; i++)
    if (b[i] > 3) s += a[2];
  return s;
}
