#include <flat_set>
#include <iostream>
bool armed;
struct K {
  int v = 0;
  K(int v) : v(v) {}
  K(const K&) = default;
  K& operator=(const K& o) { if (armed) throw 1; v = o.v; return *this; }
  bool operator<(const K& o) const { return v < o.v; }
};
int main() {
  std::flat_set<K> m;
  for (int i = 1; i < 6; i++) m.insert(K(i * 10));
  armed = true;
  try { m.insert(K(5)); } catch (int) { std::cout << "thrown\n"; }
  bool ok = true;
  for (auto i = m.begin(); i != m.end(); ++i)
    if (i + 1 != m.end() && !(*i < *(i + 1))) ok = false;
  std::cout << "sorted and unique " << ok << "\n";
}
