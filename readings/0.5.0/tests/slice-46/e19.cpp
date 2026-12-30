#include <cmath>
#include <cstdio>
int main() {
  int inexact = 0, inexact_f = 0;
  const int q[][4] = {{1, 2, 2, 3}, {2, 3, 6, 7}, {1, 4, 8, 9}, {4, 4, 7, 9}, {2, 6, 9, 11}, {6, 6, 7, 11}, {3, 4, 12, 13}, {2, 5, 14, 15}, {2, 10, 11, 15}, {1, 12, 12, 17}, {8, 9, 12, 17}};
  for (auto& r : q) {
    volatile double a = r[0], b = r[1], c = r[2];
    volatile float x = r[0], y = r[1], z = r[2];
    inexact += std::hypot(a, b, c) != r[3];
    inexact_f += std::hypot(x, y, z) != r[3];
  }
  std::printf("%d %d\n", inexact, inexact_f);
}
