#include <algorithm>
#include <cstdio>
#include <iterator>
#include <random>
int main() {
  int a[] = {1, 2, 3, 4};
  std::mt19937 g(1);
  auto e = std::ranges::shuffle(std::counted_iterator(a, 4), std::default_sentinel, g);
  std::printf("%d %d\n", a[0] + a[1] + a[2] + a[3], (int)e.count());
}
