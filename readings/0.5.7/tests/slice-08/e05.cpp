#include <cstdio>
#include <iterator>
#include <ranges>
#include <type_traits>
#include <vector>
struct In {
  int d[3];
  struct End {
    const int* e;
    friend bool operator==(const int* p, End x) { return p == x.e; }
  };
  const int* begin() const { return d; }
  End end() const { return {d + 3}; }
};
int main() {
  std::vector<In> v{{{1, 2, 3}}, {{4, 5, 6}}};
  int s = 0;
  for (int i : v | std::views::join) s = s * 10 + i;
  std::printf("%d %d\n", s, std::is_same_v<decltype(v | std::views::join), std::ranges::join_view<std::ranges::ref_view<std::vector<In>>>>);
}
