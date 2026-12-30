typedef unsigned char V __attribute__((vector_size(32)));
V f(V a, V b) { return a * b; }
