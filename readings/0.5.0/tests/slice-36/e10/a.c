void use(long);
void bad1(void); void bad2(void); void bad3(void); void bad4(void);
void from_variable(long lo, long n) {
  for (long i = lo; i < n; i++) {
    use(i);
    if (i + 1 > n) bad1();
  }
}
void from_variable_int(int lo, int n) {
  for (int i = lo; i < n; ++i) {
    use(i);
    if (i + 1 <= n) use(1); else bad2();
  }
}
void below_start(int n, int* p) {
  for (int i = 5; i < n; i++) {
    use(i);
    if (i - 3 <= 1) bad3();
    p[i - 3] = 0;
  }
}
long clipped(const int* a, long lo, long n) {
  long s = 0;
  for (long i = lo; i < n; i++) {
    long e = i + 1 < n ? i + 1 : n;
    if (e > n) bad4();
    for (long k = i; k < e; k++) s += a[k] * s;
  }
  return s;
}
