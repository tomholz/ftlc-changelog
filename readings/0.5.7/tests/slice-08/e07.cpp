#include <cstdio>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
namespace r = std::ranges;
int main() {
  std::vector<int> v{1};
  auto c = r::ref_view(std::as_const(v));
  std::printf("%d %d\n", std::is_same_v<decltype(std::views::as_const(v)), r::ref_view<const std::vector<int>>>,
              std::is_same_v<decltype(std::views::as_const(c)), decltype(c)>);
}
