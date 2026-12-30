#include <expected>
#include <cstdio>
#include <type_traits>
struct X {
  int v;
  explicit X(int i) : v(i) {}
  explicit X(const X&) = default;
  explicit X(X&&) = default;
};
int main() {
  using E = std::expected<X, int>;
  std::printf("%d %d\n", std::is_convertible_v<const X&, E>, std::is_constructible_v<E, const X&>);
}
