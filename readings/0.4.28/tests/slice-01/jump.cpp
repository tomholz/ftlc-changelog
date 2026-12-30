#include <cstdio>
constexpr int f(int n) {
  switch (n) {
    int x;
    case 1: x = 5; return x;
    default: x = n * 2; return x + 1;
  }
}
static_assert(f(1) == 5 && f(4) == 9);
int main() { std::printf("%d %d\n", f(1), f(4)); }
