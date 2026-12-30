#include <cstdio>
struct A { int k; A(int, int = 0) : k(1) {} };
struct B : A { using A::A; B(int) : A(0) { k = 2; } };
int f(B b) { return b.k; }
int main() { B a{1}; B b = 1; B* p = new B(1); B c = B(1); std::printf("%d %d %d %d %d\n", a.k, b.k, p->k, c.k, f(1)); }
