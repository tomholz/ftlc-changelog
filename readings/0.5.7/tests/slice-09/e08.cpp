#include <functional>
#include <cstdio>
#include <type_traits>
struct G {
  int operator()(int x) { return 2 * x; }
};
template <class T, class... A> constexpr bool can = requires(T t, A... a) { t(a...); };
int main() {
  auto b = std::bind<long>(G{}, std::placeholders::_1);
  auto c = std::bind(G{}, 5);
  using B = decltype(b);
  using C = decltype(c);
  std::printf("%ld %d %d %d %d\n", b(4), can<B&, int>, can<const B&, int>, can<B&, int*>, can<const C&>);
}
