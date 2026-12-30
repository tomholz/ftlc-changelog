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

F f_pop8(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = (u8)__builtin_popcount(a[i]); }
F f_pop32(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = (u32)__builtin_popcount(a[i]); }
F f_clz(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = (u32)__builtin_clz(a[i] | 1); }
F f_ctz(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = (u32)__builtin_ctz(a[i] | 0x80000000u); }
F f_rev8(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) { u8 x = a[i]; x = (u8)((x >> 1 & 0x55) | (x & 0x55) << 1); x = (u8)((x >> 2 & 0x33) | (x & 0x33) << 2); d[i] = (u8)(x >> 4 | x << 4); } }
F f_swap32(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = __builtin_bswap32(a[i]); }
F f_shift(u32* d, const u32* a, const u32* b, long n) { for (long i = 0; i < n; i++) d[i] = a[i] << (b[i] & 31); }
F f_rot(u32* d, const u32* a, const u32* b, long n) { for (long i = 0; i < n; i++) d[i] = a[i] << (b[i] & 31) | a[i] >> (-b[i] & 31); }
static u8 a8[N], d8[N]; static u32 a32[N], b32[N], d32[N];
int main(void) {
    fill(a8, sizeof a8); fill(a32, sizeof a32); fill(b32, sizeof b32); for (int i = 0; i < N; i++) a32[i] >>= i % 32; a32[9] = 0;
    f_pop8(d8, a8, N); SHOW(d8); f_pop32(d32, a32, N); SHOW(d32); f_clz(d32, a32, N); SHOW(d32); f_ctz(d32, a32, N); SHOW(d32);
    f_rev8(d8, a8, N); SHOW(d8); f_swap32(d32, a32, N); SHOW(d32); f_shift(d32, a32, b32, N); SHOW(d32); f_rot(d32, a32, b32, N); SHOW(d32); puts("");
}
