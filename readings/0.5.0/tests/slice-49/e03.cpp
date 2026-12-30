#include <cstdio>
#include <iterator>
#include <unordered_set>
static int live, eqs, throw_at = -1;
struct K {
  int v;
  K(int x) : v(x) { live++; }
  K(const K& o) : v(o.v) { live++; }
  ~K() { live--; }
};
struct H { std::size_t operator()(const K& k) const noexcept { return k.v; } };
struct E {
  bool operator()(const K& a, const K& b) const {
    if (eqs++ == throw_at) throw 1;
    return a.v == b.v;
  }
};
int main() {
  int changed = 0, leaked = 0;
  for (int t = 0; t < 6; t++) {
    std::unordered_multiset<K, H, E> a;
    throw_at = -1;
    for (int i = 0; i < 6; i++) a.emplace(i / 3);
    K k(1);
    int before = live, size = (int)a.size();
    eqs = 0;
    throw_at = t;
    bool thrown = false;
    try { a.insert(a.begin(), k); } catch (int) { thrown = true; }
    throw_at = -1;
    if (!thrown) continue;
    changed += std::distance(a.begin(), a.end()) != size;
    leaked += live != before;
  }
  printf("after an insertion whose comparison threw: elements changed %d, objects left over %d\n", changed != 0, leaked != 0);
}
