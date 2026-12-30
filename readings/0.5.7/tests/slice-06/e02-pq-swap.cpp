#include <cstdio>
#include <queue>
#include <vector>
static int swaps;
struct Cmp { bool operator()(int a, int b) const { return a < b; } };
void swap(Cmp&, Cmp&) noexcept { ++swaps; }
int main() {
  std::priority_queue<int, std::vector<int>, Cmp> a, b;
  a.push(1);
  a.swap(b);
  std::printf("%d %zu\n", swaps, b.size());
}
