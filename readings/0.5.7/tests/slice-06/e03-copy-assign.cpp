#include <algorithm>
#include <cstdio>
#include <type_traits>
struct S {
  int v;
  S() = default;
  S(const S&) = default;
  S& operator=(const S&) = default;
  template <class T> requires std::is_same_v<T, S> S& operator=(T& o) { v = o.v + 100; return *this; }
};
static_assert(std::is_trivially_copyable_v<S>);
int main() {
  S a[3], b[3];
  for (int i = 0; i < 3; i++) a[i].v = i, b[i].v = 0;
  std::copy(a, a + 3, b);
  std::printf("%d %d %d\n", b[0].v, b[1].v, b[2].v);
  std::copy_n(a, 2, b);
  std::printf("%d %d %d\n", b[0].v, b[1].v, b[2].v);
  std::copy_backward(a, a + 3, b + 3);
  std::printf("%d %d %d\n", b[0].v, b[1].v, b[2].v);
}
