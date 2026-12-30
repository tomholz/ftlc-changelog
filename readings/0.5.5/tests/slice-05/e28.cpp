#include <cstdio>
constexpr unsigned _BitInt(5) add(unsigned _BitInt(5) a, unsigned _BitInt(5) b) { a += b; ++a; return a; }
constexpr int sg() { signed _BitInt(5) v = 15; v = (signed _BitInt(5))(v + 1); return (int)v; }
constexpr int loop() { unsigned _BitInt(3) v = 0; int n = 0; do { ++v; ++n; } while (v != 0 && n < 100); return n; }
constexpr long long big() { unsigned _BitInt(40) v = ~(unsigned _BitInt(40))0; v += 2; return (long long)v; }
static_assert(add(30, 4) == 3);
template <int N> struct I { static constexpr int v = N; };
int main() { printf("%d %d %d %lld\n", I<(int)add(31, 1)>::v, I<sg()>::v, I<loop()>::v, big()); }
