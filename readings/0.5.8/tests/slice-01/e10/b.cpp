#include "h.hpp"
#include <cstdio>
int first();
template <class F> int call(F f) { return f(4); }
int main() {
  auto p = pick<int>;
  auto q = pack<int>;
  int (*r)(int) = pick;
  std::printf("%d %d %d %d %d\n", p(4), q(4), r(4), call(pack<int>), first());
}
