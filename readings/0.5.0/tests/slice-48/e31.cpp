#include <cstdio>
#include <unordered_map>
int left = -1, calls;
struct E { bool operator()(int a, int b) const { calls++; if (left >= 0 && left-- == 0) throw 1; return a == b; } };
int main() {
  int bad = 0;
  for (int k = 0; k < 8; k++) {
    std::unordered_multimap<int, int, std::hash<int>, E> m;
    left = -1; for (int i = 0; i < 6; i++) m.emplace(i % 2, i);
    std::size_t n = m.size(); left = k; bool thrown = false;
    int one[] = {1, 1}; 
    std::pair<const int, int> r[] = {{1, 1}, {1, 2}};
    try { m.insert(r, r + 1); } catch (int) { thrown = true; }
    left = -1; std::size_t seen = 0; for (auto& p : m) seen += p.first >= 0;
    bad += seen != m.size() || (thrown && m.size() != n); (void)one;
  }
  std::unordered_multimap<int, int, std::hash<int>, E> m; m.reserve(64); for (int i = 0; i < 6; i++) m.emplace(1, i);
  calls = 0; m.emplace(1, 9);
  printf("inconsistent after a throw: %d; comparisons for one insertion: %d\n", bad, calls);
}
