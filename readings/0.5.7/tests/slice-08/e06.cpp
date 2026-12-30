#include <cstdio>
#include <iterator>
#include <list>
#include <ranges>
struct A {
  std::list<int> l{1, 2, 3};
  int n = 3;
  auto begin() const { return l.begin(); }
  auto end() const { return l.end(); }
  const int& size() const { return n; }
};
struct No {};
struct B {
  std::list<int> l{1, 2, 3};
  auto begin() const { return l.begin(); }
  auto end() const { return l.end(); }
  No size() const { return {}; }
  friend int size(const B&) { return 3; }
};
int main() { std::printf("%d %d\n", std::ranges::sized_range<A>, std::ranges::sized_range<B>); }
