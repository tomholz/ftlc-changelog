#include <cstdio>
#include <cstdlib>
#include <new>
void* operator new(std::size_t n);
void* operator new[](std::size_t n);
void operator delete(void* p) noexcept;
void operator delete[](void* p) noexcept;
int main() {
    void* p = operator new[](16);
    void* q = ::operator new(8);
    std::puts(p && q ? "ok" : "null");
    operator delete[](p);
    ::operator delete(q);
}
