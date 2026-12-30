// The program's operator new and delete serve the array and sized forms that it declares but does not define.
#include <cstddef>
#include <cstdio>
#include <cstdlib>
static int news, dels;
void* operator new[](std::size_t);
void operator delete[](void*) noexcept;
void operator delete(void*, std::size_t) noexcept;
void* operator new(std::size_t n) { ++news; return std::malloc(n); }
void operator delete(void* p) noexcept { ++dels; std::free(p); }
int main() {
    void* a = operator new[](10);
    operator delete[](a);
    void* b = operator new(10);
    operator delete(b, std::size_t(10));
    std::printf("%d %d\n", news, dels);
}
