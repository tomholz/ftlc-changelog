#include <cstdio>
#include <cstdlib>
#include <list>
#include <new>
int n;
void* operator new(std::size_t s) { ++n; return std::malloc(s); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
int main() { std::list<int> l; l.reverse(); l.sort(); std::printf("%d\n", n); }
