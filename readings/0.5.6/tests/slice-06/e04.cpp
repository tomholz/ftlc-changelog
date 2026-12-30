#include <algorithm>
#include <cstdio>
#include <iterator>
#include <vector>
// Functions of the program with the names of library algorithms, found by argument-dependent lookup.
namespace app {
struct Item { int v; bool operator<(const Item& o) const { return v < o.v; } bool operator==(const Item& o) const { return v == o.v; } };
template <class It, class T> It lower_bound(It f, It, const T&) { std::puts("app::lower_bound"); return f; }
template <class It, class T> It upper_bound(It f, It, const T&) { std::puts("app::upper_bound"); return f; }
}
int main() {
  app::Item a[] = {{1}, {2}, {3}};
  std::printf("%d\n", std::binary_search(a, a + 3, app::Item{3}));
  auto r = std::equal_range(a, a + 3, app::Item{2});
  std::printf("%d %d\n", int(r.first - a), int(r.second - a));
}
