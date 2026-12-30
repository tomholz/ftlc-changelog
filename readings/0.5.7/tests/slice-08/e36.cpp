#include <cstdio>
#include <type_traits>
struct T {
  explicit T(int) noexcept(false) {}
  T(long) noexcept {}
};
struct D {
  D(int) noexcept {}
  ~D() {}
};
int main() { std::printf("%d %d\n", std::is_nothrow_convertible_v<int, T>, std::is_nothrow_convertible_v<int, D>); }
