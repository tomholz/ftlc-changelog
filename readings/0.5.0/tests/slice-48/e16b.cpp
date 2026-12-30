#include <array>
#include <cstdio>
#include <ranges>
#include <utility>
namespace r = std::ranges;
using A = std::array<int, 4>;
template <class W> bool inside(W& w) {
  auto lo = (const char*)&w, p = (const char*)&*w.begin();
  return p >= lo && p < lo + sizeof w;
}
template <class W> void t(W a) { (void)a.begin(); W c = std::move(a); printf("%d ", inside(c)); }
int main() {
  auto even = [](int x) { return x % 2 == 0; };
  t(r::filter_view(r::owning_view(A{1, 4, 5, 6}), even));
  t(r::drop_while_view(r::owning_view(A{2, 4, 5, 6}), even));
  puts("");
}
