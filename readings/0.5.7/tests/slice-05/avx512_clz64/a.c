void f(unsigned long* restrict o, const unsigned long* a, long n) {
  for (long i = 0; i < n; i++) o[i] = (unsigned long)__builtin_clzl(a[i] | 1);
}
