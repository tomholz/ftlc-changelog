#include <atomic>
#include <cstdio>
#include <cstring>
#include <new>
struct S { char c; int i; };
int main() {
  alignas(S) unsigned char x[sizeof(S)], y[sizeof(S)];
  std::memset(x, 0x11, sizeof x);
  std::memset(y, 0x22, sizeof y);
  S* a = reinterpret_cast<S*>(x);
  S* b = reinterpret_cast<S*>(y);
  a->c = b->c = 1;
  a->i = b->i = 2;
  std::atomic<S> v(*a);
  bool r1 = v.compare_exchange_strong(*b, S{3, 4});
  std::memset(y, 0x22, sizeof y);
  b->c = 1, b->i = 2;
  alignas(std::atomic_ref<S>::required_alignment) S t;
  std::memcpy(&t, x, sizeof(S));
  bool r2 = std::atomic_ref<S>(t).compare_exchange_strong(*b, S{3, 4});
  std::printf("%d %d\n", r1, r2);
}
