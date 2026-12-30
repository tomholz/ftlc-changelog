#include <iostream>
#include <unordered_map>
int copies;
struct Key {
  int v;
  Key(int v) : v(v) {}
  Key(const Key& o) : v(o.v) { ++copies; }
  bool operator==(const Key& o) const { return v == o.v; }
};
struct Derived : Key { using Key::Key; };
struct Hash { std::size_t operator()(const Key& k) const { return k.v; } };
int main() {
  std::unordered_map<Key, int, Hash> m;
  m.emplace(1, 2);
  Derived d(1);
  copies = 0;
  bool f = m.find(d) != m.end(), c = m.contains(d);
  int n = (int)m.count(d);
  std::cout << f << c << n << " copies " << copies << "\n";
}
