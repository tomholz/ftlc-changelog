#include <cstdio>
struct P { int a, b, c, d; };
template <class T> int f(T t) { auto [x, ...r, z] = t; return x * 100 + (0 + ... + r) * 10 + z + (int)sizeof...(r); }
int main() { printf("%d\n", f(P{1, 2, 3, 4})); }
