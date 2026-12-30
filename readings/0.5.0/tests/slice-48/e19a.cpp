#include <cstdio>
#include <list>
#include <ranges>
#include <vector>
template <class R> void f(R& r) {
  for (auto [x, y, z] : r | std::views::adjacent<3>) printf("%d%d%d ", x, y, z);
  for (auto s : r | std::views::slide(2)) { for (int x : s) printf("%d", x); printf(","); }
  printf("%zu;", (std::size_t)std::ranges::distance(r | std::views::slide(9)));
}
int main() { std::vector<int> a{1, 2, 3, 4, 5}, e; std::list<int> l{6, 7, 8, 9}; f(a); f(l); f(e); puts(""); }
