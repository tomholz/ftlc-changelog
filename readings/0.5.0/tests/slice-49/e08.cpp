#include <cstdio>
#include <initializer_list>
#include <unordered_map>
int main() {
  std::initializer_list<std::pair<const int, int>> il = {{1, 2}, {3, 4}};
  std::unordered_map<int, int> m(il, 10);
  std::unordered_multimap<int, int> n(il, 10, std::hash<int>());
  printf("%d %d\n", (int)m.size(), (int)n.size());
}
