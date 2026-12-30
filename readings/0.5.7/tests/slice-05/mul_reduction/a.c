unsigned f(const unsigned* a, long n) {
  unsigned p = 1;
  for (long i = 0; i < n; i++) p *= a[i];
  return p;
}
