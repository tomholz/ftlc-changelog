// ranges algorithms on elements of a namespace with functions of the same names.
#include <algorithm>
#include <cstdio>
#include <vector>
namespace app {
struct Item {
  int v;
  auto operator<=>(const Item&) const = default;
};
int calls = 0;
template <class A> void sort(A, A) { ++calls; }
template <class A> void stable_sort(A, A) { ++calls; }
template <class A> A max_element(A a, A) { ++calls; return a; }
template <class A> A min_element(A a, A) { ++calls; return a; }
template <class A> A rotate(A a, A, A) { ++calls; return a; }
template <class A, class C> void nth_element(A, A, A, C) { ++calls; }
}
int main() {
  app::Item v[3] = {{3}, {1}, {2}};
  std::printf("%d %d ", std::ranges::max_element(v)->v, std::ranges::min_element(v)->v);
  std::ranges::nth_element(v, v + 1);
  std::printf("%d ", v[1].v);
  std::ranges::sort(v);
  std::ranges::stable_sort(v);
  std::ranges::rotate(v, v + 1);
  std::printf("%d%d%d %d\n", v[0].v, v[1].v, v[2].v, app::calls);
}
