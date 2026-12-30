#include <cstdio>
constexpr int f() { int u; int v = 1; u; (void)u; (void)(v, u); for (int i = 0; i < 3; ++i, u) v += i; int& r = u; r; u = 5; return u + v; }
struct S { int a; constexpr S() : a(1) {} };
constexpr int g(const int& r) { r; (void)r; return 3; }
static_assert(f() == 9);
template <int N> struct I { static constexpr int v = N; };
extern int ext;
constexpr int h() { ext; (void)ext; return ext, 6; }
int ext = 2;
int main() { printf("%d %d\n", I<f()>::v, I<h()>::v); }
