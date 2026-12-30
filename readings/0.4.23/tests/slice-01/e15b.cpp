#include <cstdio>
#include <random>
int main() {
  std::mt19937 g(42);
  std::binomial_distribution<int> d(1000, 0.4);
  for (int i = 0; i < 8; ++i) std::printf("%d ", d(g));
  std::puts("");
}
