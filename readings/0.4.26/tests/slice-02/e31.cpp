#include <cstdio>
struct I { int p, q; };
struct S { int a; I i; };
S s;
template <int* P> const char* f() { return __PRETTY_FUNCTION__; }
int main() { puts(f<&s.a>()); puts(f<&s.i.q>()); }
