#include <cstdio>
#include <cstdlib>
#include <new>
#include <valarray>
int count;
void* operator new(std::size_t n) { ++count; return std::malloc(n); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() {
  std::valarray<double> a(1.0, 1000), b(2.0, 1000), c(3.0, 1000);
  count = 0;
  std::valarray<double> r = a + b * c - a;
  std::printf("%g allocations %d\n", r[5], count);
}
