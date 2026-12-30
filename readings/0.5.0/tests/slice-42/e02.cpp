#include <cstdint>
#include <cstdio>
#include <initializer_list>
// The index runs across the middle of its 64-bit range; the address itself is a normal one.
[[gnu::noinline]] uint32_t sum(uintptr_t base, uint64_t from, uint64_t to) {
    uint32_t s = 0;
    for (uint64_t i = from; i != to; ++i) s += *(const unsigned char*)(base + i);
    return s;
}
int main() {
    static unsigned char d[512];
    for (int i = 0; i < 512; ++i) d[i] = (unsigned char)(i * 7);
    int bad = 0;
    for (uint64_t before : {0u, 8u, 16u, 32u, 64u, 128u, 200u})
        for (uint64_t n : {16u, 33u, 64u, 96u, 100u, 256u, 300u}) {
            uint64_t from = (uint64_t(1) << 63) - before;
            uint32_t want = 0;
            for (uint64_t i = 0; i < n; ++i) { volatile uint32_t x = d[i]; want += x; }
            bad += sum((uintptr_t)d - from, from, from + n) != want;
        }
    printf("wrong sums: %d\n", bad);
}
