// mdspan deduced from an array and from a pointer.
#include <cstdio>
#include <mdspan>
#include <type_traits>
int main() {
  int a[5] = {1, 2, 3, 4, 5};
  int* p = a;
  std::mdspan m(a);
  std::mdspan z(p);
  static_assert(std::is_same_v<decltype(m), std::mdspan<int, std::extents<std::size_t, 5>>>);
  static_assert(std::is_same_v<decltype(z), std::mdspan<int, std::extents<std::size_t>>>);
  std::printf("%d %d %d\n", (int)m.rank(), (int)m.extent(0), (int)z.rank());
}
