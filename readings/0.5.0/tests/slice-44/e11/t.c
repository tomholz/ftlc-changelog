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

F f_rev8(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[n - 1 - i]; }
F f_rev16(u16* d, const u16* a, long n) { for (long i = 0; i < n; i++) d[i] = (u16)(a[n - 1 - i] + 3); }
F f_revw(s32* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[n - 1 - i] * 5; }
static u8 a8[N], d8[N]; static u16 a16[N], d16[N]; static s32 d32[N];
int main(void) { fill(a8, sizeof a8); fill(a16, sizeof a16); f_rev8(d8, a8, N); SHOW(d8); f_rev16(d16, a16, N); SHOW(d16); f_revw(d32, a8, N); SHOW(d32); puts(""); }
