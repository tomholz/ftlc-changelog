#include <cstdio>
struct B { int v; constexpr B(int x) : v(x) {} virtual int f() const { return v; } };
extern B b;
int early = b.v;
B b(5);
int main() { std::printf("%d %d\n", early, b.f()); }
