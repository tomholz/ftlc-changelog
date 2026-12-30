unsigned f(const unsigned* a, const int* c, long n) {
  unsigned p = ~0u;
  for (long i = 0; i < n; i++)
    if (c[i] > 3) p &= a[i];
  return p;
}
