#include <cstdio>
struct A { int v; A(int k) : v(k) {} A(const A& o) : v(o.v) {} ~A() {} };
int f(A&) { return 1; }
int f(const A&) { return 2; }
int main() { std::printf("%d\n", f(({ A a(3); a; }))); }
