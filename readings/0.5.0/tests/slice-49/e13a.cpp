#include <cstdio>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <vector>
int main() {
  std::vector<std::pair<int, long>> v{{1, 2}, {3, 4}};
  std::vector<int> w{1, 2};
  std::allocator<int> al;
  std::allocator<std::pair<const int, long>> pl;
  std::unordered_set s(w.begin(), w.end(), 8, al);
  std::unordered_map m(v.begin(), v.end(), 8, std::hash<int>(), pl);
  std::unordered_set r(std::from_range, w, 8, std::hash<int>());
  static_assert(std::is_same_v<decltype(s), std::unordered_set<int>>);
  static_assert(std::is_same_v<decltype(m), std::unordered_map<int, long>>);
  static_assert(std::is_same_v<decltype(r), std::unordered_set<int>>);
  printf("%d %d %d\n", (int)s.size(), (int)m.size(), (int)r.size());
}
