#include <future>
#include <cstdio>
struct L { int operator()(int x) & { return x + 1; } };
struct C { int operator()(int x) const& noexcept { return x + 2; } };
int main() {
  std::packaged_task t{L{}};
  std::packaged_task u{C{}};
  auto f = t.get_future(); auto g = u.get_future();
  t(4); u(4);
  std::printf("%d %d\n", f.get(), g.get());
}
