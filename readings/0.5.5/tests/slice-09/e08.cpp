#include <cstdio>
#include <generator>
#include <ranges>
std::generator<int> down(int n) {
  if (n == 0) {
    co_yield 7;
    co_return;
  }
  auto g = down(n - 1);
  co_yield std::ranges::elements_of(g);
}
int main() {
  int sum = 0;
  for (int i : down(20000)) sum += i;
  std::printf("%d\n", sum);
}
