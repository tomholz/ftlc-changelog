#include <cstdio>
template <class T, int N> T first(T __attribute__((vector_size(N * sizeof(T)))) v, T (&)[N]) { return v[0]; }
template <class T> T second(__attribute__((vector_size(4 * sizeof(T)))) T v) { return v[1]; }
int main() { int __attribute__((vector_size(16))) v{7, 8}; int a[4]; std::printf("%d %d\n", first(v, a), second<int>(v)); }
