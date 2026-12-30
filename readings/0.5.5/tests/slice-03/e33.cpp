#include <cstdio>
struct B { using T = int; };
struct D : B {};
struct X { int v; };
X x(D::T);
X x(D::T a) { return X{a + 1}; }
int main() { X y(D::T); std::printf("%d %d\n", x(2).v, y(3).v); }
X y(int a) { return X{a * 2}; }
