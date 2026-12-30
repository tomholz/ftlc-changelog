#include <cstdio>
namespace n { struct A { int v; A(int x) : v(x) {} }; }
struct A : n::A { A(int x, int y) : n::A(x + y) {} A() : A(3, 4) {} };
int main() { A a; printf("%d\n", a.v); }
