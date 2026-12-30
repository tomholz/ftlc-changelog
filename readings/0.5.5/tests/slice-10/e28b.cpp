#include <cstdio>
#include <cstdlib>
#include <new>
#include <string>
int count;
void* operator new(std::size_t n) { ++count; return std::malloc(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() {
  std::u16string from(5000, u'b'), s, t;
  count = 0;
  s.append(5000, u'a');
  int fill = count;
  count = 0;
  t.append(from.data(), 5000);
  std::printf("size %d %d allocations %d %d\n", (int)s.size(), (int)t.size(), fill, count);
}
