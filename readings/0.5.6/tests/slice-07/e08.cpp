// Elements of a namespace that has a function template named move: std::erase, map::insert, vector::insert.
#include <cstdio>
#include <map>
#include <vector>
namespace app {
struct Item {
  int v = 0;
  Item(int x) : v(x) {}
  Item(const Item& o) : v(o.v) {}
  Item(Item&& o) noexcept(false) : v(o.v) {}
  Item& operator=(const Item&) = default;
  bool operator==(const Item& o) const { return v == o.v; }
  bool operator<(const Item& o) const { return v < o.v; }
};
int calls = 0;
template <class T> T&& move(T&& t) { ++calls; return static_cast<T&&>(t); }
}
int main() {
  std::vector<app::Item> v{1, 2, 3};
  std::erase(v, app::Item(1));
  app::Item more[2] = {5, 6};
  v.insert(v.begin(), more, more + 2);
  std::map<app::Item, app::Item> m;
  m.insert({app::Item(1), app::Item(2)});
  std::printf("%d %d %d\n", (int)v.size(), (int)m.size(), app::calls);
}
