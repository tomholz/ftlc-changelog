// Implicit conversion through an inherited constructor that has default arguments.
#include <cstdio>
struct B { int v; B(int a, int b = 2) : v(a * 10 + b) {} };
struct D : B { using B::B; };
int f(D d) { return d.v; }
int f(const char*) { return 0; }
int main() { std::printf("%d\n", f(1)); }
