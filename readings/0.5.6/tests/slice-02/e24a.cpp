#include <ranges>
#include <vector>
#include <cstdio>
template <class R> void f(std::ranges::range_value_t<R> x);
template <class R> void f(std::iter_value_t<std::ranges::iterator_t<R>> x) { std::printf("f %d\n", x); }
int main() { f<std::vector<int>>(3); }
