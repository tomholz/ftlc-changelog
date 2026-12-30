#include <cstdio>
#include <list>
#include <ranges>
#include <set>
int main() {
  std::list<int> l{1, 2, 3, 4, 5, 6, 7}; std::set<int> s{1, 2, 3, 4};
  auto a = l | std::views::stride(3); auto b = l | std::views::chunk(3); auto c = s | std::views::stride(2);
  printf("%zu %zu %zu ", (std::size_t)a.size(), (std::size_t)b.size(), (std::size_t)c.size());
  for (int x : a | std::views::reverse) printf("%d ", x);
  for (auto x : b | std::views::reverse) printf("%d ", *x.begin());
  for (int x : c | std::views::reverse) printf("%d ", x);
  puts("");
}
