#include <chrono>
#include <cstdio>
struct R {
  int v = 0;
  constexpr R() = default;
  constexpr R(int v) : v(v) {}
};
template <> struct std::chrono::duration_values<R> {
  static constexpr R zero() { return R(0); }
  static constexpr R min() { return R(-5); }
  static constexpr R max() { return R(5); }
};
int main() {
  using D = std::chrono::duration<R>;
  using T = std::chrono::time_point<std::chrono::system_clock, D>;
  std::printf("%d %d\n", T::min().time_since_epoch().count().v, T::max().time_since_epoch().count().v);
}
