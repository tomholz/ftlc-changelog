void h(int *a, int *b, int n) {
  for (int i = 0; i < n; ++i) {
    int j = i + 3, k = j * 5;
    a[k] = j;
    b[j] = k ^ a[i];
  }
}
