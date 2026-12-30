#include <cstdio>
#include <utility>
#include <initializer_list>
struct X { int v; explicit X(int n) : v(n) {} };
struct Agg { int a, b; };
int f(std::pair<X, int>) { return 1; }
int f(long, long = 0) { return 2; }
int g(std::initializer_list<std::pair<X, int>>) { return 1; }
int g(std::initializer_list<Agg>) { return 2; }
int main() { std::printf("%d\n", g({{1, 2}, {3, 4}})); }
