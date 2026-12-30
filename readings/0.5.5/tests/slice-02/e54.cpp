#include <cstdio>
#include <algorithm>
#include <vector>
int main() { std::vector<int> v{4, 2, 7}; struct P { int a; }; P p = std::ranges::min(P{3}, P{1}, {}, &P::a); const int x = 1, y = 2; printf("%d %d %d %d %d\n", std::ranges::min(v), std::ranges::max(3, 5), p.a, &std::ranges::min(x, y) == &x, std::ranges::max({1, 9, 3}, std::ranges::greater{})); }
