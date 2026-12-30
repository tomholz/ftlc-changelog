#include <atomic>
#include <cstdio>
#include <vector>
int main() {
  int a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  std::vector<std::atomic<int>> v(a, a + 3);
  v.assign(a, a + 9);
  printf("%d %zu\n", v[8].load(), v.size());
}
