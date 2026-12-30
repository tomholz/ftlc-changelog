#include <algorithm>
#include <cstdio>
struct X {};
template <class F> constexpr bool fe = requires(int (&v)[2], F f) { std::ranges::for_each(v, f); };
template <class F> constexpr bool fen = requires(int* p, F f) { std::ranges::for_each_n(p, 1, f); };
template <class S> constexpr bool sw = requires(int* p, S s) { std::ranges::swap_ranges(p, s, p, s); };
int main() { std::printf("%d%d%d %d%d%d\n", fe<int (*)(int)>, fen<int (*)(int)>, sw<int*>, fe<X>, fen<X>, sw<X>); }
