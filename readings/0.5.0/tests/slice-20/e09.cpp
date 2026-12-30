#include <algorithm>
#include <cstdio>
#include <utility>
struct T { int v; };
int swaps = 0;
template <> void std::swap<T>(T& a, T& b) noexcept { ++swaps; int t = a.v; a.v = b.v; b.v = t; }
int main() { T a[4] = {{1}, {2}, {3}, {4}}; std::reverse(a, a + 4); std::printf("%d %d\n", a[0].v, swaps); }
