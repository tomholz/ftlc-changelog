#include <vector>
#include <cstdio>
int main() {
  std::vector<bool> b{true, false};
  std::vector<bool>::swap(b[0], b[1]);
  std::printf("%d %d\n", (int)b[0], (int)b[1]);
}
