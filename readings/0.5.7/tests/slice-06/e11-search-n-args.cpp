#include <algorithm>
#include <cstdio>
int main() {
  int a[] = {1, 2, 2, 3};
  std::printf("%d\n", (int)(std::search_n<int*, int, int>(a, a + 4, 2, 2) - a));
}
