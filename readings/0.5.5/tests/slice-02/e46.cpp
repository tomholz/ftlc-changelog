#include <cstdio>
#include <new>
#include <type_traits>
int main() { void* (*n)(std::size_t, const std::nothrow_t&) noexcept = &::operator new; void (*d)(void*, std::size_t) noexcept = &::operator delete; void* (*n1)(std::size_t) = &operator new; void* p = n(8, std::nothrow); void* q = n1(4); printf("%d %d\n", p != nullptr, q != nullptr); d(p, 8); d(q, 4); }
