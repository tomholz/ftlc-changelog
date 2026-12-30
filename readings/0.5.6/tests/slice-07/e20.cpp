// Parallel algorithms on lists of elements from a namespace with functions of the same names.
#include <algorithm>
#include <cstdio>
#include <execution>
#include <list>
#include <vector>
namespace app {
struct Item {
  int v;
  auto operator<=>(const Item&) const = default;
};
int calls = 0;
template <class I, class F> void for_each(I, I, F) { ++calls; }
template <class I, class F> long count_if(I, I, F) { ++calls; return -1; }
template <class I, class F> I find_if(I a, I, F) { ++calls; return a; }
template <class I> void fill(I, I, const Item&) { ++calls; }
}
int main() {
  std::list<app::Item> l{{1}, {2}, {3}};
  int sum = 0;
  std::for_each(std::execution::par, l.begin(), l.end(), [&](app::Item& i) { sum += i.v; });
  auto odd = [](const app::Item& i) { return i.v % 2 == 1; };
  auto two = [](const app::Item& i) { return i.v == 2; };
  int n = (int)std::count_if(std::execution::par, l.begin(), l.end(), odd);
  int f = std::find_if(std::execution::par, l.begin(), l.end(), two)->v;
  std::printf("%d %d %d %d\n", sum, n, f, app::calls);
}
