#include <array>
#include <iostream>
#include <mdspan>
int main() {
  using E = std::extents<int, 0, 3>;
  using M = std::layout_stride::mapping<E>;
  M a(E{}, std::array<int, 2>{5, 1}), b(E{}, std::array<int, 2>{3, 1});
  using S = std::layout_stride::mapping<std::extents<int>>;
  std::cout << a.is_exhaustive() << b.is_exhaustive() << ' ' << M::is_always_exhaustive() << S::is_always_exhaustive() << '\n';
}
