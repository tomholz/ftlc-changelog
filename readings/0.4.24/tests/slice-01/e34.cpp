#include <cstdio>
#include <vector>
namespace my { namespace std { struct vector { int v = 8; }; int f() { return 9; } } }
int main() { my::std::vector x; std::printf("%d %d\n", x.v, my::std::f()); }
