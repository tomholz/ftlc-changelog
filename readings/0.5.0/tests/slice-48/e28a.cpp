#include <atomic>
#include <cstdio>
#include <vector>
int main() {
  int a[] = {1, 2, 3};
  std::vector<std::atomic<int>> v(a, a + 3);
  printf("%d %zu\n", v[2].load(), v.size());
}
