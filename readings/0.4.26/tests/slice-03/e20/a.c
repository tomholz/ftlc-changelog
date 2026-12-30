int g(int c, const int *a, const int *b, const int *t, int n) {
  const int *p;
  int x = 0;
  if (c) { x += *a * 7; p = a; }
  else { x -= *b ^ t[3]; p = b; }
  for (int i = 0; i < n; ++i)
    if (t[i] > x) x += *p + i;
  return x;
}
