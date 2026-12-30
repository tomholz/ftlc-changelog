#include <iostream>
#include <mdspan>
#include <type_traits>
#include <utility>
int main() {
  int d[24] = {};
  std::mdspan<int, std::extents<int, 4, 6>> m(d);
  auto a = std::submdspan(m, std::pair{1, 3}, std::full_extent);
  auto b = std::submdspan(m, 1, std::pair{1, 3});
  auto c = std::submdspan(m, std::full_extent, 1);
  std::cout << std::is_same_v<decltype(a)::layout_type, std::layout_right>
            << std::is_same_v<decltype(b)::layout_type, std::layout_right>
            << std::is_same_v<decltype(c)::layout_type, std::layout_stride> << '\n';
}
