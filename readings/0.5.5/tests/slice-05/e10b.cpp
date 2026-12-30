#include <cstdio>
struct B { int f(int) { return 1; } };
struct D : private B { int f(char*) { return 3; } private: using B::f; };
struct F : D { using D::f; int f(long, long) { return 4; } };
int main() { F f; printf("%d\n", f.f(1L, 1L)); }
