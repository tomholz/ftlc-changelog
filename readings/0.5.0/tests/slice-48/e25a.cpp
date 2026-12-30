#include <concepts>
#include <cstdio>
#include <utility>
struct X { int v; X(int a) : v(a) {} X(const X&) = delete; X& operator=(const X&) = delete; friend void swap(X& a, X& b) { std::swap(a.v, b.v); } };
int main() { printf("%d %d\n", (int)std::swappable<std::pair<X, int>>, (int)std::is_swappable_v<std::pair<X, int>>); }
