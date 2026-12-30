#include <cstdio>
#include <iterator>
#include <list>
#include <ranges>
#include <type_traits>
namespace r = std::ranges;
namespace v = std::views;
struct P { bool operator()(int i) const { return i > 1; } };

int main() {
  std::list<int> l{1, 2, 0, 3};
  auto s = r::subrange(std::counted_iterator(l.begin(), 4), std::default_sentinel);
  using S = decltype(s);
  std::printf("split %d\n", std::is_same_v<decltype(s | v::split(0)), r::split_view<S, r::single_view<int>>>);
  std::printf("filter %d\n", std::is_same_v<decltype(s | v::filter(P{})), r::filter_view<S, P>>);
  std::printf("common %d\n", std::is_same_v<decltype(s | v::common), r::common_view<S>>);
}
