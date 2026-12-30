#include <cstdio>
struct S { int f(); };
int S::S::f() { return 8; }
struct Base { struct In { int g(); In(); }; };
struct D : Base {};
int D::In::g() { return 9; }
D::In::In() {}
int main() { S s; D::In i; printf("%d %d\n", s.f(), i.g()); }
