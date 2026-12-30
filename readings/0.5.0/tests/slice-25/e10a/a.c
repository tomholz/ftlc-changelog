typedef signed char V __attribute__((vector_size(32)));
V f(V v, int n) { return v >> n; }
