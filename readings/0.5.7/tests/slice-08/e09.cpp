#include <algorithm>
#include <cstdio>
struct B {
  operator bool() const { return true; }
  void operator!() const = delete;
};
struct Eq { B operator()(int, int) const { return {}; } };
template <class F> constexpr bool can = requires(int* p, F f) { std::ranges::equal(p, p, p, p, f); };
int main() { std::printf("%d %d\n", can<std::ranges::equal_to>, can<Eq>); }
