#include <cstdio>
#include <vector>
struct Any { template <class T> Any(T) {} };
struct P { int v; };
int f(const std::vector<int>&) { return 1; }
int f(const std::vector<P>&) { return 2; }
int g(const std::vector<int>&) { return 1; }
int g(const std::vector<Any>&) { return 2; }
int main() { P a{1}, b{2}; std::printf("%d %d\n", f({a, b}), g({a, b})); }
