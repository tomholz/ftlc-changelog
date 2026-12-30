#include <ranges>
#include <vector>
#include <concepts>
#include <cstdio>
template <class R> concept A = std::integral<std::ranges::range_value_t<R>>;
template <class R> concept B = std::integral<std::iter_value_t<std::ranges::iterator_t<R>>> && std::ranges::sized_range<R>;
template <A R> int f(const R&) { return 1; }
template <B R> int f(const R&) { return 2; }
int main() { std::vector<int> v; std::printf("%d\n", f(v)); }
