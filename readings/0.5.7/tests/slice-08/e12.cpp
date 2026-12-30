#include <algorithm>
#include <cstdio>
#include <iterator>
#include <random>
#include <vector>
struct X {};
using V = std::vector<int>;
template <class F> constexpr bool fe = requires(V& v, F f) { std::ranges::for_each(v, f); };
template <class F> constexpr bool fen = requires(V& v, F f) { std::ranges::for_each_n(v.begin(), 1, f); };
template <class G> constexpr bool sh = requires(V& v, G g) { std::ranges::shuffle(v, g); };
template <class G> constexpr bool sa = requires(V& v, G g) { std::ranges::sample(v, v.begin(), 1, g); };
template <class S> constexpr bool sw = requires(int* p, S s) { std::ranges::swap_ranges(p, s, p, s); };
int main() {
  auto ok = [](int) {};
  std::printf("%d%d%d%d%d ", fe<decltype(ok)>, fen<decltype(ok)>, sh<std::mt19937>, sa<std::mt19937>, sw<int*>);
  std::printf("%d%d%d%d%d\n", fe<X>, fen<X>, sh<X>, sa<X>, sw<X>);
}
