#include <cstdio>
#include <queue>
#include <type_traits>
#include <vector>
struct Cmp { int k; explicit Cmp(int k) : k(k) {} bool operator()(int a, int b) const { return a % k < b % k; } };
int main() {
  std::printf("%d %d\n", std::is_default_constructible_v<std::priority_queue<int, std::vector<int>, Cmp>>,
              std::is_default_constructible_v<std::priority_queue<int>>);
}
