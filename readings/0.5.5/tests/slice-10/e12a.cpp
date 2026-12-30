#include <flat_map>
#include <iostream>
bool armed;
struct V {
  int v = 0;
  V(int v) : v(v) {}
  V(const V&) = default;
  V& operator=(const V& o) { if (armed) throw 1; v = o.v; return *this; }
};
int main() {
  std::flat_map<int, V> m;
  for (int i = 0; i < 4; i++) m.emplace(i, V(i));
  armed = true;
  try { m.erase(m.begin()); } catch (int) { std::cout << "thrown\n"; }
  std::cout << "keys and values agree " << (m.keys().size() == m.values().size()) << "\n";
}
