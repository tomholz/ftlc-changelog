#include <atomic>
#include <cstdio>
#include <cstring>
#include <new>
struct alignas(8) S { char c; int i; };
static S mk(unsigned char fill) {
  S s;
  std::memset((void*)&s, fill, sizeof s);
  s.c = 1, s.i = 2;
  return s;
}
int main() {
  S a = mk(0x55), e = mk(0xaa);
  static std::atomic<S> x;
  x.store(a);
  bool ok = x.compare_exchange_strong(e, S{3, 4});
  S r = x.load();
  std::printf("%d %d %d\n", ok, r.c, r.i);
}
