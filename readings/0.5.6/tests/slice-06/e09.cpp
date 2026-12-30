#include <cstdio>
#include <iterator>
#include <ranges>
#include <vector>
template <class R> requires std::input_iterator<std::ranges::iterator_t<R>> const char* pick(const R&, int) { return "iterator"; }
template <std::ranges::input_range R> const char* pick(const R&, int) { return "range"; }
int main() { std::vector<int> v; std::puts(pick(v, 0)); }
