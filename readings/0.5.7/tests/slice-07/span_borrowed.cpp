#include <iostream>
#include <ranges>
#include <span>
int g[3] = {1, 2, 3};
struct V {
  int* begin() const { return g; }
  int* end() const { return g + 3; }
};
template <> inline constexpr bool std::ranges::enable_borrowed_range<V> = true;
int main() {
  std::span<int> s(V{});
  std::cout << s.size() << s[2] << '\n';
}
