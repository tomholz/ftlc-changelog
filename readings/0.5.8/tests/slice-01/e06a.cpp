#include <flat_map>
#include <cstdio>
#include <utility>
#include <vector>
int main() {
  std::vector<std::pair<int, char>> v{{2, 'b'}, {1, 'a'}, {1, 'c'}};
  std::flat_map m(v.begin(), v.end());
  std::flat_multimap n(v.begin(), v.end());
  std::printf("%zu %c %zu\n", m.size(), m.begin()->second, n.size());
}
