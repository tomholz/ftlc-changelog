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

F f_three(u32* d, const u8* a, const u16* b, const u32* c, long n) { for (long i = 0; i < n; i++) d[i] = (a[i] + b[i]) * 3u ^ c[i]; }
F f_both(u8* d, u32* e, const u16* a, const u8* b, long n) { for (long i = 0; i < n; i++) { u32 v = a[i] * 5u + b[i]; d[i] = (u8)(v >> 4); e[i] = v; } }
F f_wide(s64* d, const s16* a, const s32* b, long n) { for (long i = 0; i < n; i++) d[i] = (s64)a[i] * b[i] + 7; }
F f_pick(u16* d, const u8* a, const u16* b, const s32* c, long n) { for (long i = 0; i < n; i++) d[i] = (u16)(c[i] > 0 ? a[i] : b[i] >> 2); }
static u8 a8[N], b8[N], d8[N]; static s16 a16[N]; static u16 d16[N]; static s32 a32[N], d32[N]; static s64 d64[N];
int main(void) {
    fill(a8, sizeof a8); fill(b8, sizeof b8); fill(a16, sizeof a16); fill(a32, sizeof a32);
    f_three((u32*)d32, a8, (u16*)a16, (u32*)a32, N); SHOW(d32); f_both(d8, (u32*)d32, (u16*)a16, a8, N); SHOW(d8); SHOW(d32);
    f_wide(d64, a16, a32, N); SHOW(d64); f_pick(d16, a8, (u16*)a16, a32, N); SHOW(d16); puts("");
}
