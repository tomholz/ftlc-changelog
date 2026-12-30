#include <cstdio>
#include <span>
static int sum(std::span<const int> s) { int n = 0; for (int i : s) n += i; return n; }
int main() { std::printf("%d %d\n", sum({1, 2, 3}), sum({{4, 5}})); }
