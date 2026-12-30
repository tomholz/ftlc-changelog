#include <cstdio>
#include <utility>
struct T { int v; };
int swaps = 0;
template <> void std::swap<T>(T& a, T& b) noexcept { ++swaps; int t = a.v; a.v = b.v; b.v = t; }
int main() { T x[2]{}, y[2]{}; std::swap(x, y); int n = swaps; std::pair<T, int> p{}, q{}; std::swap(p, q); std::printf("%d %d\n", n, swaps - n); }
