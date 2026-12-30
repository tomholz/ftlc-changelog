#include <future>
#include <cstdio>
namespace app {
int calls = 0;
struct Box { int v; Box(int x) : v(x) {} Box(Box&& o) : v(o.v) {} };
template <class T> T&& move(T& t) { ++calls; return static_cast<T&&>(t); }
}
int main() {
  std::promise<app::Box> p;
  auto f = p.get_future();
  p.set_value(app::Box(7));
  int v = f.get().v;
  std::printf("%d %d\n", v, app::calls);
}
