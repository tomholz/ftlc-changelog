#include <cstdio>
int gone;
struct D { int n; constexpr D(int n) : n(n) {} constexpr ~D() { if (!__builtin_is_constant_evaluated()) gone += n; } };
struct S { static constexpr D a[2] = {D(1), D(2)}; };
static_assert(S::a[1].n == 2);
template <int N> struct I { static constexpr int v = N; };
int main() { printf("%d %d\n", I<S::a[1].n>::v, gone); }
