long f(const long* a, long n) {
  long m = a[0];
  for (long i = 0; i < n; i++) m = a[i] < m ? a[i] : m;
  return m;
}
