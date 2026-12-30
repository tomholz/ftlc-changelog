#include <cstdio>
#include <new>
int main() {
  void* (*n)(std::size_t, const std::nothrow_t&) noexcept = &::operator new;
  void* (*a)(std::size_t, std::align_val_t) = &::operator new;
  void (*d)(void*, std::align_val_t) noexcept = &::operator delete;
  void* p = n(8, std::nothrow);
  void* q = a(64, std::align_val_t(64));
  std::printf("%d %d\n", p != nullptr, (unsigned long)q % 64 == 0);
  ::operator delete(p);
  d(q, std::align_val_t(64));
}
