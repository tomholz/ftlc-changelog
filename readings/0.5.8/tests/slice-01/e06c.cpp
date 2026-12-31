#include <flat_map>
#include <flat_set>
#include <cstdio>
#include <ranges>
#include <utility>
#include <vector>
int main() {
  std::vector<std::pair<int, char>> v{{2, 'b'}, {1, 'a'}};
  std::vector<int> w{5, 4, 5};
  std::flat_map m(std::from_range, v);
  std::flat_set s(std::from_range, w);
  std::flat_set i{3, 1, 2};
  std::printf("%zu %zu %zu\n", m.size(), s.size(), i.size());
}
