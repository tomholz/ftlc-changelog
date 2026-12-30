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

F f_adds(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; i++) { int v = a[i] + b[i]; d[i] = (u8)(v > 255 ? 255 : v); } }
F f_subs(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; i++) { int v = a[i] - b[i]; d[i] = (u8)(v < 0 ? 0 : v); } }
F f_adds16(s16* d, const s16* a, const s16* b, long n) { for (long i = 0; i < n; i++) { int v = a[i] + b[i]; d[i] = (s16)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); } }
F f_avg(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; i++) d[i] = (u8)((a[i] + b[i] + 1) >> 1); }
F f_diff(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; i++) d[i] = (u8)(a[i] > b[i] ? a[i] - b[i] : b[i] - a[i]); }
F f_mulr(s16* d, const s16* a, const s16* b, long n) { for (long i = 0; i < n; i++) { int v = (a[i] * b[i] + 0x4000) >> 15; d[i] = (s16)(v > 32767 ? 32767 : v); } }
static u8 a8[N], b8[N], d8[N]; static s16 a16[N], b16[N], d16[N];
int main(void) {
    fill(a8, sizeof a8); fill(b8, sizeof b8); fill(a16, sizeof a16); fill(b16, sizeof b16); a16[3] = b16[3] = -32768;
    f_adds(d8, a8, b8, N); SHOW(d8); f_subs(d8, a8, b8, N); SHOW(d8); f_adds16(d16, a16, b16, N); SHOW(d16);
    f_avg(d8, a8, b8, N); SHOW(d8); f_diff(d8, a8, b8, N); SHOW(d8); f_mulr(d16, a16, b16, N); SHOW(d16); puts("");
}
