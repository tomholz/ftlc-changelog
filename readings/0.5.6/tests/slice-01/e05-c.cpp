#include <vector>
#include <cstdio>
struct A { int n; constexpr A(int k) : n(k) {} };
constexpr bool f(const A& a) { return a.n == 2; }
static_assert(f(A(2)) && !f(3));
static_assert(undeclared_thing > 0);
int main() {}
