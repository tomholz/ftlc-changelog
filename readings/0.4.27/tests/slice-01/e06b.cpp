#include <cstdio>
#include <cstdlib>
#include <list>
#include <memory>
#include <new>
#include <vector>
static int count;
extern "C" void* counted_new(std::size_t n) { ++count; return std::malloc(n); }
extern "C" void counted_delete(void* p) noexcept { count += 100; std::free(p); }
void* operator new(std::size_t n) __attribute__((alias("counted_new")));
void operator delete(void* p) noexcept __attribute__((alias("counted_delete")));
int main() {
  { std::vector<int> v(100, 1); std::printf("vector %d\n", count); }
  std::printf("vector gone %d\n", count);
  { std::list<int> l{1, 2}; auto p = std::make_unique<int>(3); std::printf("list and unique_ptr %d\n", count); }
  std::printf("gone %d\n", count);
}
