#include <cstdio>
#include <map>
#include <unordered_set>
int copies;
struct P { P() {} P(const P&) { copies++; } bool operator()(const std::pair<const int, int>& p) const { return p.first & 1; } bool operator()(int x) const { return x & 1; } };
int main() {
  std::map<int, int> m{{1, 1}, {2, 2}, {3, 3}}; std::unordered_set<int> s{1, 2, 3};
  P p;
  std::erase_if(m, p); int a = copies; copies = 0;
  std::erase_if(s, p);
  printf("left %zu %zu, predicate copies %d %d\n", m.size(), s.size(), a, copies);
}
