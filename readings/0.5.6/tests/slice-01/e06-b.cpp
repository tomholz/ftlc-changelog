#include <cstdio>
struct P { int x; };
template <int N> struct S { static constexpr int v = N; };
int main() { std::printf("%d\n", S<P{3 > 2}.x>::v); }
