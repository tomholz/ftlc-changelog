#include <cstdio>
template <int N> int __attribute__((vector_size(N * 4))) splat(int x) { int __attribute__((vector_size(N * 4))) r{}; for (int i = 0; i < N; i++) r[i] = x; return r; }
template <class T, int N> T first(T __attribute__((vector_size(N * sizeof(T)))) v) { return v[0]; }
int main() { auto v = splat<4>(7); std::printf("%d %d\n", (int)sizeof v, first<int, 4>(v)); }
