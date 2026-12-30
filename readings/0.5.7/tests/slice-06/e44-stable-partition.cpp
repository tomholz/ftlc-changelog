#include <algorithm>
#include <cstdio>
static int moves;
struct S {
  int v;
  S(int v = 0) : v(v) {}
  S(S&& o) noexcept : v(o.v) { ++moves; }
  S& operator=(S&& o) noexcept { v = o.v; ++moves; return *this; }
};
int main() {
  S a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  std::stable_partition(a, a + 8, [](const S& s) { return s.v < 9; });
  std::printf("%s\n", moves == 0 ? "no moves when all satisfy the predicate" : "elements moved");
}
