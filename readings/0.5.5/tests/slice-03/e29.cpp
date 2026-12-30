#include <cstdio>
struct B { int b = 1; };
struct A { struct : B { int x = 2; int sum() { return b + x; } } m; };
int main() { A a; std::printf("%d %d\n", a.m.sum(), a.m.b); }
