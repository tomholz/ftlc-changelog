#include <cstdio>
struct K { int v; friend constexpr bool same(K a, K b) { return a.v == b.v; } };
int f(K k);
int main() { std::printf("%d\n", f(K{3})); }
