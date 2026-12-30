#include <cmath>
#include <cstdio>
int main() {
  _Float32 x = 3, y = 4;
  std::printf("%g\n", (double)std::pow(x, y));
  std::fflush(stdout);
  std::printf("%g\n", (double)std::hypot(x, y));
}
