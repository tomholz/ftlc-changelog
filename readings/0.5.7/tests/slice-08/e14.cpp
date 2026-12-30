#include <algorithm>
#include <cstdio>
#include <functional>
#include <ranges>
int main() {
  int a[] = {3, 1, 4, 1, 5, 9, 2, 6}, n = 0;
  auto v = std::ranges::subrange(a, a + 8) | std::views::transform([&n](int i) { ++n; return i; });
  auto m = std::ranges::max_element(v.begin(), v.end(), std::ranges::greater{});
  std::printf("%d", *m);
  std::printf(" calls %d\n", n - 1);
}
