#include <cstdio>
#include <type_traits>
#include <unordered_map>
int main() {
  std::unordered_map m(std::initializer_list<std::pair<const int, long>>{{1, 2}, {3, 4}});
  static_assert(std::is_same_v<decltype(m), std::unordered_map<int, long>>);
  printf("%d\n", (int)m.size());
}
