#include <cstdio>
#include <functional>
template <template <class> class F> struct Holder { F<int(int)> f; };
int main() {
  Holder<std::function> h{[](int x) { return x + 1; }};
  Holder<std::move_only_function> m{[](int x) { return x + 2; }};
  std::printf("%d %d\n", h.f(1), m.f(1));
}
