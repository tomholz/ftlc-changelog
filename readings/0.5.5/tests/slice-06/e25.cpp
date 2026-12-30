// The literal 0 where a std::function is needed, with overloads and in aggregates.
#include <cstdio>
#include <functional>
#include <type_traits>
#include <vector>
struct A { std::function<void()> f; int n; };
struct W { W(std::function<void()> f, int n) : v(f ? 1 : n) {} int v; };
int f(std::function<void()> g, int) { return g ? 1 : 2; }
int f(int, std::vector<int>) { return 3; }
int h(A) { return 4; }
int h(std::vector<const char*>) { return 5; }
template <class... T> concept F = requires(T... t) { f(0, t...); };
int main() { A a{0, 3}; W w(0, 5); std::printf("%d %d %d %d %d\n", a.n, w.v, f(0, 1), h({0, 7}), F<int>); }
