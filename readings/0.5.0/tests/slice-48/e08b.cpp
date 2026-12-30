#include <cstdio>
#include <unordered_set>
int live, peak;
struct K {
  int v; K(int x) : v(x) { up(); } K(const K& o) : v(o.v) { up(); } ~K() { live--; }
  static void up() { if (++live > peak) peak = live; }
  bool operator==(const K& o) const { return v == o.v; }
};
struct H { std::size_t operator()(const K& k) const { return k.v; } };
int main() {
  std::unordered_set<K, H> a, b;
  for (int i = 0; i < 6; i++) a.emplace(i), b.emplace(100 + i);
  peak = live; a = b;
  printf("extra objects alive during the copy: %d, equal %d\n", peak - 12, a == b);
}
