#include <cstdio>
#include <memory_resource>
#include <unordered_set>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 2};
  std::pmr::polymorphic_allocator<int> al;
  std::pmr::unordered_set<int> a(v.begin(), v.end(), al);
  std::pmr::unordered_multiset<int> b({1, 2, 2}, al);
  printf("%d %d\n", (int)a.size(), (int)b.size());
}
