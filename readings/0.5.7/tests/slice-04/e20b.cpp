// A pointer to machine code that is not the program's own, with float parameters and a float result.
#include <cstdio>
#include <cstring>
#include <sys/mman.h>
int main() {
    static const unsigned char code[] = {0xF3, 0x0F, 0x5C, 0xC1, 0xC3}; // xmm0 -= xmm1; ret
    void* m = mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    std::memcpy(m, code, sizeof code);
    mprotect(m, 4096, PROT_READ | PROT_EXEC);
    float (*f)(float, float) = reinterpret_cast<float (*)(float, float)>(m);
    std::printf("%g\n", double(f(5.5f, 2.0f)));
}
