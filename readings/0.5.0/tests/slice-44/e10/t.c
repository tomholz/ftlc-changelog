#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
#define F __attribute__((noinline)) void
#define N 70
static u32 seed = 1;
static u32 rnd(void) { seed = seed * 1103515245u + 12345u; return seed >> 7 ^ seed << 19; }
static void fill(void* p, size_t n) { for (size_t i = 0; i < n; i++) ((volatile u8*)p)[i] = (u8)(rnd() >> 9); }
static u32 sum(const void* p, size_t n) { u32 h = 7; for (size_t i = 0; i < n; i++) h = h * 31 + ((const volatile u8*)p)[i]; return h; }
#define SHOW(x) printf("%08x ", sum(x, sizeof x))

F f_div(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] / 10; }
F f_div16(u16* d, const u16* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] / 7; }
static u8 b[400]; static u16 w[400];
int main(void) {
    u32 h = 0;
    for (int off = -40; off <= 40; off++)
        for (long n = 0; n <= N; n++) {
            fill(b, sizeof b); f_div(b + 100 + off, b + 100, n); h = h * 31 + sum(b, sizeof b);
            fill(w, sizeof w); f_div16(w + 100 + off, w + 100, n); h = h * 31 + sum(w, sizeof w);
        }
    printf("%08x\n", h);
}
