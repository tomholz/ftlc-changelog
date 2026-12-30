// partial_sort and partition on elements of a namespace with a function template named iter_swap.
#include <algorithm>
#include <cstdio>
namespace app {
struct Item {
  int v;
  auto operator<=>(const Item&) const = default;
};
int calls = 0;
template <class A> void iter_swap(A, A) { ++calls; }
}
int main() {
  app::Item v[4] = {{4}, {3}, {1}, {2}};
  std::ranges::partial_sort(v, v + 2);
  std::printf("%d %d %d\n", v[0].v, v[1].v, app::calls);
  std::partition(v, v + 4, [](const app::Item& i) { return i.v > 2; });
  std::printf("%d %d\n", v[0].v > 2 && v[1].v > 2, app::calls);
}
