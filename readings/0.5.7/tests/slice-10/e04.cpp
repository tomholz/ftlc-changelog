#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
static char pool[1 << 20];
static unsigned long used = 16;
extern "C" void* malloc(size_t n) {
  void* p = pool + ((unsigned long)-(long)(uintptr_t)pool & 63) + used;
  used += (n + 63) / 64 * 64;
  return p;
}
extern "C" void free(void*) {}
struct alignas(64) A { int v; };
int main() {
  std::vector<A> a, b;
  a.reserve(2);
  b.push_back(A{1});
  std::printf("%d %d\n", (int)((uintptr_t)a.data() % 64), (int)((uintptr_t)b.data() % 64));
}
