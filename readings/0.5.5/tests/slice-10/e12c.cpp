#include <flat_map>
#include <iostream>
int fuse = 0;
struct K {
  int v;
  K(int v) : v(v) {}
  K(K&& o) : v(o.v) { if (fuse && !--fuse) throw 1; o.v = -1; }
  K& operator=(K&& o) { v = o.v; o.v = -1; return *this; }
  bool operator<(const K& o) const { return v < o.v; }
};
int main() {
  std::flat_map<K, int> m;
  bool thrown = false;
  for (int i = 1; i < 100 && !thrown; i++) {
    fuse = 6;
    try { m.emplace(i, i); } catch (int) { thrown = true; }
  }
  bool ok = m.keys().size() == m.values().size();
  for (std::size_t i = 0; i < m.keys().size(); i++) ok = ok && m.keys()[i].v == m.values()[i];
  std::cout << "thrown " << thrown << " each key still has its value " << ok << "\n";
}
