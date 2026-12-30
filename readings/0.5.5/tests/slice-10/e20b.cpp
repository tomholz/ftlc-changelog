#include <cstdio>
typedef __int128 V __attribute__((vector_size(16)));
int main() {
  V a = {1}, b = {1};
  V s = a + b;
  auto e = a == b;
  std::printf("%d %d eq %d %d size %d\n", (int)s[0], 0, (int)e[0], 0, (int)sizeof e);
}
