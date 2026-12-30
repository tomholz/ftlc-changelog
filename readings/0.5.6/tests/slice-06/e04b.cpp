#include <algorithm>
#include <cstdio>
#include <iterator>
namespace app {
struct Item { int v; };
template <class It, class D> void advance(It&, D) { std::puts("app::advance"); }
template <class A, class B> void iter_swap(A, B) { std::puts("app::iter_swap"); }
template <class It, class P> bool any_of(It, It, P) { std::puts("app::any_of"); return true; }
}
int main() {
  app::Item a[] = {{1}, {2}, {3}, {4}};
  std::rotate(a, a + 1, a + 4);
  std::printf("%d %d\n", a[0].v, std::next(a)->v);
  std::printf("%d\n", std::none_of(a, a + 4, [](const app::Item& i) { return i.v > 9; }));
}
