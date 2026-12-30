#include <cstdio>
struct Empty {};
struct Z { Empty e[0]; constexpr int f() const { return 3; } static constexpr int k = 4; };
extern Z& gz;
constexpr int a = gz.f();
int arg(const Z& z) { constexpr int b = z.f(); static_assert(z.f() == 3); return b; }
template <int N> struct I { static constexpr int v = N; };
Z zz; Z& gz = zz;
int main() { printf("%d %d %d\n", a, arg(zz), I<gz.f()>::v); }
