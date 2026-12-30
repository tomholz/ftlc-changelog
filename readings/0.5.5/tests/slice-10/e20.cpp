#include <cstdio>
typedef __int128 V __attribute__((vector_size(32)));
int main() {
  V a = {1, 2}, b = {1, 5};
  V s = a + b;
  auto e = a == b;
  std::printf("%d %d eq %d %d size %d\n", (int)s[0], (int)s[1], (int)e[0], (int)e[1], (int)sizeof e);
}
