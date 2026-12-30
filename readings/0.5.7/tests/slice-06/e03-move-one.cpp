#include <algorithm>
#include <cstdio>
struct M {
  int v;
  M() = default;
  M(const M&) = default;
  M& operator=(M&&) = default;
  M& operator=(const M&) = delete;
};
int main() {
  M a[2], b[2];
  a[0].v = 4, a[1].v = 5;
  std::move(a, a + 2, b);
  std::printf("%d %d\n", b[0].v, b[1].v);
  std::move(a, a + 1, b + 1);
  std::printf("%d %d\n", b[0].v, b[1].v);
}
