// C++26 pack indexing as a template argument.
#include <cstdio>
template <int N> struct I { static constexpr int v = N; };
template <int... N> int f() { return I<N...[1]>::v * 10 + I<N...[0]>::v; }
int main() { std::printf("%d\n", f<3, 4, 5>()); }
