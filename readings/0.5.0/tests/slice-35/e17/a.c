void f(int *restrict d, const int *restrict s, int n) {
  for (int i = 0; i < n; i++)
    for (int j = 0; j < 4; j++) d[4 * i + j] = s[4 * i + 3 - j];
}
