#include <cstdio>
#include <initializer_list>
struct J { int n; J(int a) : n(a) {} J(std::initializer_list<J> l) : n(100 + (int)l.size()) {} J(const J&) = default; };
int main() { J a(1); auto b{a}; auto c{J(2)}; J d{a}; printf("%d %d %d\n", b.n, c.n, d.n); }
