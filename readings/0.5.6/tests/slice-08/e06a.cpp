#include <future>
#include <cstdio>
int twice(int x) noexcept { return 2 * x; }
int main() {
  std::packaged_task t(twice);
  auto f = t.get_future();
  t(4);
  std::printf("%d\n", f.get());
}
