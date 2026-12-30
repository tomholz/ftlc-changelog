#include <algorithm>
#include <concepts>
#include <cstdio>
#include <utility>
#include <vector>
struct X { int v; X(int a) : v(a) {} X(const X&) = delete; X& operator=(const X&) = delete; friend void swap(X& a, X& b) { std::swap(a.v, b.v); } };
using P = std::pair<X, int>; using Q = std::pair<P, X>; using R = std::pair<X, int[2]>; using N = std::pair<std::pair<int, X>, std::pair<X, X>>;
int main() {
  printf("%d%d%d%d %d%d%d\n", (int)std::swappable<Q>, (int)std::is_swappable_v<Q>, (int)std::swappable<N>, (int)std::swappable<P[2]>, (int)std::is_swappable_v<P[2]>, (int)std::swappable_with<P&, P&>, (int)std::is_nothrow_swappable_v<P>);
  P a(1, 2), b(3, 4); std::ranges::swap(a, b); printf("%d %d\n", a.first.v, b.second);
}
