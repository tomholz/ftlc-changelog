#include <iostream>
#include <mdspan>
#include <type_traits>
int main() {
  int d[12] = {};
  std::extents e(std::integral_constant<int, 3>{}, 4);
  std::mdspan m(d, std::integral_constant<int, 3>{}, 4);
  std::cout << (e.static_extent(0) == 3) << (m.static_extent(0) == 3) << (m.static_extent(1) == std::dynamic_extent) << '\n';
}
