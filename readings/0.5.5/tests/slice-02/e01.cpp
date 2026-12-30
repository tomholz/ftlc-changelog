#include <cstdio>
struct S { static int v; static int f() { return 5; } enum E { q = 2 }; };
int S::v = 3;
using Base = S;
struct D : Base { int g() { return Base::S::f() + Base::S::v; } };
int main() { D d; printf("%d %d %d\n", Base::S::f(), d.g(), Base::S::q); }
