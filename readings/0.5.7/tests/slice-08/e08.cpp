#include <cstdio>
#include <ranges>
#include <sstream>
#include <vector>
int main() {
  std::istringstream in("1 2 3");
  for (auto [a, b] : std::views::cartesian_product(std::views::istream<int>(in), std::vector<int>{7, 8})) std::printf("%d%d ", a, b);
  std::puts("");
}
