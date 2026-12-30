#include <iostream>
#include <mdspan>
int main() {
  std::layout_stride::mapping<std::extents<int, 2, 3>> m;
  std::cout << m.stride(0) << m.stride(1) << ' ' << m.required_span_size() << '\n';
}
