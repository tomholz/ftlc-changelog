#include <concepts>
#include <cstdio>
#include <ranges>
#include <span>
int main() {
  int a[] = {1, 2, 3}; std::span<int> s(a);
  auto f = s | std::views::filter([](int x) { return x > 1; });
  printf("%d %d\n", (int)std::same_as<decltype(f.base()), std::span<int>>, (int)f.base().size());
  static_assert(std::same_as<decltype(f), std::ranges::filter_view<std::span<int>, std::remove_cvref_t<decltype(f.pred())>>>);
}
