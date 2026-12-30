#include <cstdio>
#include <cstdlib>
#include <new>
static int count;
extern "C" void* counted_new(std::size_t n) { ++count; return std::malloc(n); }
void* operator new(std::size_t n) __attribute__((alias("counted_new")));
int main() {
  alignas(8) char room[8];
  void* a = ::operator new(8);
  void* b = ::operator new(8, std::nothrow);
  void* c = ::operator new(8, room);
  std::printf("%d %d %d\n", a != nullptr, b != nullptr, c == room);
}
