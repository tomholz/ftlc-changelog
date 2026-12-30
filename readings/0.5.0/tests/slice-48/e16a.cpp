#include <algorithm>
#include <array>
#include <cstdio>
#include <ranges>
#include <string>
#include <utility>
namespace v = std::views;
int main() {
  using A = std::array<int, 4>;
  auto odd = [](int x) { return x % 2 != 0; };
  { auto a = A{2, 4, 5, 6} | v::filter(odd); (void)a.begin(); auto b = std::move(a); int* p = &*b.begin(); auto lo = (char*)&b, hi = lo + sizeof b; printf("%d %d\n", *p, (char*)p >= lo && (char*)p < hi); }
  { auto a = A{2, 4, 5, 6} | v::drop_while([](int x) { return x % 2 == 0; }); (void)a.begin(); auto b = std::move(a); int* p = &*b.begin(); auto lo = (char*)&b, hi = lo + sizeof b; printf("%d %d\n", *p, (char*)p >= lo && (char*)p < hi); }
  { auto a = A{2, 4, 5, 6} | v::chunk_by(std::ranges::less{}); (void)a.begin(); auto b = std::move(a); int* p = &*(*b.begin()).begin(); int* q = &*(*b.begin()).end() - 1; auto lo = (char*)&b, hi = lo + sizeof b; printf("%d %d\n", *p, (char*)q >= lo && (char*)q < hi); }
}
