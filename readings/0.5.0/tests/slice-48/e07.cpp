#include <cstdio>
#include <set>
#include <unordered_set>
struct K { int v; K(int x) : v(x) {} K(const K&) = delete; bool operator<(const K& o) const { return v < o.v; } bool operator==(const K& o) const { return v == o.v; } };
struct H { std::size_t operator()(const K& k) const { return k.v; } };
int main() {
  int a[] = {3, 1, 2, 1};
  std::set<K> s; s.insert(a, a + 4);
  std::unordered_set<K, H> u; u.insert(a, a + 4);
  printf("%zu %zu\n", s.size(), u.size());
}
