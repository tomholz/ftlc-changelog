#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
#define F __attribute__((noinline)) void
#define N 203
static u32 seed = 1;
static u32 rnd(void) { seed = seed * 1103515245u + 12345u; return seed >> 7 ^ seed << 19; }
static void fill(void* p, size_t n) { for (size_t i = 0; i < n; i++) ((volatile u8*)p)[i] = (u8)(rnd() >> 9); }
static u32 sum(const void* p, size_t n) { u32 h = 7; for (size_t i = 0; i < n; i++) h = h * 31 + ((const volatile u8*)p)[i]; return h; }
#define SHOW(x) printf("%08x ", sum(x, sizeof x))

F f_steps(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) { int v; if (a[i] < 50) v = a[i] * 2 + 1; else if (a[i] < 120) v = a[i] ^ 0x33; else v = 255 - a[i]; d[i] = (u8)v; } }
F f_twin(s32* d, const s16* a, long n) { for (long i = 0; i < n; i++) { if (a[i] > 100) d[i] = a[i] * 3 - 7; else d[i] = a[i] + 1000; } }
F f_tone(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; i++) { int x = a[i], y = b[i], r; if (x > y) { r = x - y; if (r > 90) r = 90 + (r >> 2); } else { r = y; if (x < 8) r = (y * 3) >> 2; } d[i] = (u8)r; } }
static u8 a8[N], b8[N], d8[N]; static s16 a16[N]; static s32 d32[N];
int main(void) {
    fill(a8, sizeof a8); fill(b8, sizeof b8); fill(a16, sizeof a16);
    f_steps(d8, a8, N); SHOW(d8); f_twin(d32, a16, N); SHOW(d32); f_tone(d8, a8, b8, N); SHOW(d8); puts("");
}
