#include <compare>
#include <cstdio>
struct X {
  int v;
  friend std::strong_ordering strong_order(X& a, X& b) { return a.v <=> b.v; }
  friend std::weak_ordering weak_order(X& a, X& b) { return a.v <=> b.v; }
  friend std::partial_ordering partial_order(X& a, X& b) { return a.v <=> b.v; }
};
int main() {
  X a{1}, b{2};
  std::printf("%d %d %d\n", std::strong_order(a, b) < 0, std::weak_order(a, b) < 0, std::partial_order(a, b) < 0);
}
