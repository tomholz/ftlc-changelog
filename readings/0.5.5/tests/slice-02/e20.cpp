#include <cstdio>
template <class... T> int f(T... t) {
  auto l = [](auto a, T... u) { return a + (0 + ... + u); };
  return l(1, t...);
}
int main() { printf("%d\n", f(2, 3)); }
