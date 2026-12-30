#include <cstdio>
#include <unordered_map>
static int moves;
struct V {
  int v;
  V(int x) : v(x) {}
  V(V&& o) : v(o.v) { moves++; }
  V(const V& o) : v(o.v) {}
};
int main() {
  std::unordered_map<long, V> m;
  std::unordered_multimap<long, V> n;
  n.insert(std::pair<int, int>(1, 2));
  int a = moves; moves = 0;
  m.insert(std::pair<int, int>(1, 2));
  int b = moves; moves = 0;
  m.emplace(std::pair<int, int>(3, 4));
  int c = moves; moves = 0;
  n.emplace(std::pair<int, int>(3, 4));
  printf("moves of the value: %d %d %d %d\n", a, b, c, moves);
}
