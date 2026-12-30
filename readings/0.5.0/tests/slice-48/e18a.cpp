#include <cstdio>
#include <list>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> a{1, 2, 3, 4, 5}; std::vector<char> b{'a', 'b', 'c'}; std::list<int> l{7, 8};
  for (auto [x, y] : std::views::zip(a, b)) printf("%d%c ", x, y);
  for (auto [x, y] : std::views::zip(std::views::iota(0), b)) printf("%d%c ", x, y);
  for (auto [x, y] : std::views::zip(a, l)) printf("%d-%d ", x, y);
  for (auto [x, y] : std::views::zip(l, a)) printf("%d-%d ", x, y);
  puts("");
}
