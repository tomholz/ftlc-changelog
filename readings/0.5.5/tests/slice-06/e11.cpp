// Assignment from a base object through "using Base::operator=;".
#include <cstdio>
struct B { int v = 0; B() = default; B(int x) : v(x) {} };
struct D : B { using B::operator=; int w = 9; };
int main() { D d; B b(4); d = b; std::printf("%d %d\n", d.v, d.w); }
