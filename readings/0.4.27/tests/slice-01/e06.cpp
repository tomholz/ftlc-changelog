#include <cstdio>
#include <cstdlib>
#include <new>
static int count;
extern "C" void* counted_new(std::size_t n) { ++count; return std::malloc(n); }
void* operator new(std::size_t n) __attribute__((alias("counted_new")));
struct S { int a[10]; };
S* volatile keep;
int main() {
  keep = new S;
  std::printf("%d\n", count);
}
