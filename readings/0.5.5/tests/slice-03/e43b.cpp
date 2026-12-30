#include <cstdio>
struct B { template <class T> struct R { char c[3]; }; };
struct D : B { struct R { char c[5]; }; R r; int f() { R q; return sizeof q; } };
struct X { char c[2]; };
struct C { template <class T> struct X { char c[7]; }; int f() { X<int> x; return sizeof x; } int g(); };
int C::g() { X<char> y; return sizeof y; }
int main() { std::printf("%d %d %d %d\n", (int)sizeof(D), D().f(), C().f(), C().g()); }
