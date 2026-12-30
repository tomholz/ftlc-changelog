#include <cstdio>
struct T { static const int v = 1; };
namespace N {
int f() { return T::v; }
int f2() { return sizeof(T); }
struct T { static const int v = 2; int a[5]; };
int g() { return T::v; }
}
int main() { std::printf("%d %d %d\n", N::f(), N::f2(), N::g()); }
