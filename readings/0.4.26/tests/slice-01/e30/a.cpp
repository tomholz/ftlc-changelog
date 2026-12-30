#include <cstdio>
#include <cstdlib>
#include <new>
static int news, dels;
void* operator new(std::size_t n, const std::nothrow_t&) noexcept { ++news; return std::malloc(n); }
void operator delete(void* p) noexcept { ++dels; std::free(p); }
void operator delete(void* p, const std::nothrow_t&) noexcept { dels += 10; std::free(p); }
int other();
int main() { int r = other(); std::printf("%d %d %d\n", r, news, dels); }
