#include <cstdio>
struct A { char c; };
namespace N { struct A { char c[7]; }; }
struct B : N::A { int f() { return sizeof(A); } A m; };
int main() { std::printf("%d %d\n", B().f(), (int)sizeof(B)); }
