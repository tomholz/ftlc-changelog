unsigned sum8(const unsigned char *a, long n) { unsigned s = 0; for (long i = 0; i < n; ++i) s += a[i]; return s; }
int dot16(const short *a, const short *b, long n) { int s = 0; for (long i = 0; i < n; ++i) s += a[i] * b[i]; return s; }
int max8(const unsigned char *a, long n) { int m = 0; for (long i = 0; i < n; ++i) m = a[i] > m ? a[i] : m; return m; }
int count8(const unsigned char *a, long n, int dummy) { int k = 0; for (long i = 0; i < n; ++i) k += a[i] == 7; return k; }
long long sumsq(const short *a, long n) { long long s = 0; for (long i = 0; i < n; ++i) s += a[i] * a[i]; return s; }
