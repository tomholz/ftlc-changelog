#include <format>
#include <cstdio>
#include <type_traits>
#include <utility>
struct X {};
int main() {
  using F = std::formatter<std::pair<X, int>, wchar_t>;
  std::printf("%d\n", std::is_default_constructible_v<F>);
}
