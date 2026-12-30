#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
int main() {
  for (int e : {-46, 140}) {
    long double v = std::ldexp(1.0L, e);
    char b[64];
    *std::to_chars(b, b + 63, v).ptr = 0;
    printf("%s reads back equal: %d\n", b, strtold(b, nullptr) == v);
  }
}
