#include <flat_map>
#include <flat_set>
#include <iostream>
struct Less {
  bool operator()(int a, int b) const { return a < b; }
  friend void swap(Less&, Less&) { throw 1; }
};
template <class M> void go(M a, M b) {
  std::cout << "noexcept " << noexcept(a.swap(b));
  if constexpr (!noexcept(a.swap(b))) {
    try { a.swap(b); } catch (int) { std::cout << " thrown, sizes " << a.size() << b.size(); }
  }
  std::cout << "\n";
}
int main() {
  std::flat_map<int, int, Less> a, b;
  a.emplace(1, 1);
  go(a, b);
  std::flat_set<int, Less> s, t;
  s.insert(1);
  go(s, t);
}
