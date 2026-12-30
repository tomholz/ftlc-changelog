#include <cstdio>
#include <ranges>
#include <unordered_map>
#include <unordered_set>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 2};
  std::allocator<int> al;
  std::unordered_set<int> a(v.begin(), v.end(), al);
  std::unordered_multiset<int> b({1, 2, 2}, al);
  std::unordered_set<int> c(std::from_range, v, al);
  std::unordered_set<int> d(std::from_range, v, 8, std::hash<int>(), std::equal_to<int>(), al);
  std::unordered_map<int, int> m({{1, 2}, {3, 4}}, al);
  printf("%d %d %d %d %d\n", (int)a.size(), (int)b.size(), (int)c.size(), (int)d.size(), (int)m.size());
}
