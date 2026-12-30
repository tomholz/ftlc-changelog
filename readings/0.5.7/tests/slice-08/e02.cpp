#include <cstdio>
#include <iterator>
#include <list>
template <class I, class S> constexpr bool can = requires(I i, S s) { std::ranges::prev(i, 1, s); };
using L = std::list<int>::iterator;
using C = std::counted_iterator<L>;
int main() { std::printf("%d %d\n", can<L, L>, can<C, std::default_sentinel_t>); }
