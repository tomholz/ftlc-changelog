__attribute__((pure, noinline)) int look(const int *p) { int s = 0; while (*p) s = s * 31 + *p++; return s; }
int f(const int *p, int c, int d) {
  int a = look(p);
  int m;
  if (c > d) m = a / (c | 1); else m = a % (d | 1);
  return m + look(p);
}
