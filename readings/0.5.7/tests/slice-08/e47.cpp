#include <cstdio>
#include <utility>
#include <variant>
static int live;
struct T {
  T() { ++live; }
  T(const T&) { ++live; }
  T(T&&) noexcept(false) { ++live; }
  T& operator=(const T&) = default;
  ~T() { --live; }
};
struct Bad {
  Bad() { throw 1; }
  Bad(const Bad&) {}
  ~Bad() {}
};
int main() {
  {
    std::variant<std::monostate, T, Bad> a, b;
    b.emplace<1>();
    try { a.emplace<2>(); } catch (int) {}
    std::printf("%d ", a.valueless_by_exception());
    a.swap(b);
    std::printf("%d %d ", (int)a.index(), b.valueless_by_exception());
  }
  std::printf("live %d\n", live);
}
