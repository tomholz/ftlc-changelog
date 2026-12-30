#include <atomic>
#include <cstdio>
struct P {
  int a;
  P() = delete;
  constexpr explicit P(int x) : a(x) {}
};
int main() {
  std::atomic<P> v{P(3)};
  P old = v.exchange(P(5));
  std::printf("%d %d\n", old.a, v.load().a);
}
