#include <cstdio>
struct A { struct B { int f(); B(); int v; }; int q; };
A::A::B::B() : v(4) {}
int A::A::B::f() { return v; }
struct D { struct E; };
struct D::D::E { int z = 9; };
int main() { A::B b; D::E e; std::printf("%d %d\n", b.f(), e.z); }
