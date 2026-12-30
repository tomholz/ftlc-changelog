long long dot(const short *a, const short *b, long n) { long long s = 0; for (long i = 0; i < n; ++i) s += a[i] * b[i]; return s; }
long long sum(const short *a, long n) { long long s = 0; for (long i = 0; i < n; ++i) s += a[i]; return s; }
