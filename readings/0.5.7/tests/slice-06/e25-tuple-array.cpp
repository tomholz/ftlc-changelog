#include <array>
#include <cstdio>
#include <tuple>
struct V {
  int v = 0;
  V() = default;
  V& operator=(int x) { v = x; return *this; }
};
int main() {
  std::tuple<V, V> t;
  std::array<int, 2> a{3, 4};
  t = a;
  std::printf("%d %d\n", std::get<0>(t).v, std::get<1>(t).v);
  t = std::array<int, 2>{5, 6};
  std::printf("%d %d\n", std::get<0>(t).v, std::get<1>(t).v);
}
