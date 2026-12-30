#include <cstdio>
#include <ranges>
#include <vector>
int main() {
  std::vector<std::vector<int>> v{{}, {1, 2}, {}, {3}, {}};
  printf("%ld ", (long)std::ranges::distance(v | std::views::join));
  std::vector<int> n{2, 0, 3};
  auto made = n | std::views::transform([](int k) { return std::vector<int>(k, k); }) | std::views::join;
  printf("%ld\n", (long)std::ranges::distance(made));
}
