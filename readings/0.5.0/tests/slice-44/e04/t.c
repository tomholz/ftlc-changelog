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

F f_u8div(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] / 10; }
F f_u16div(u16* d, const u16* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] / 7; }
F f_s16div(s16* d, const s16* a, long n) { for (long i = 0; i < n; i++) d[i] = (s16)(a[i] / 7); }
F f_u32div(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] / 7; }
F f_u32mod(u32* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] % 1000; }
F f_mulh(u32* d, const u32* a, const u32* b, long n) { for (long i = 0; i < n; i++) d[i] = (u32)((u64)a[i] * b[i] >> 32); }
static u8 a8[N], d8[N]; static u16 a16[N], d16[N]; static u32 a32[N], b32[N], d32[N];
int main(void) {
    fill(a8, sizeof a8); fill(a16, sizeof a16); fill(a32, sizeof a32); fill(b32, sizeof b32); a32[5] = ~0u; a16[5] = 0x8000;
    f_u8div(d8, a8, N); SHOW(d8); f_u16div(d16, a16, N); SHOW(d16); f_s16div((s16*)d16, (s16*)a16, N); SHOW(d16);
    f_u32div(d32, a32, N); SHOW(d32); f_u32mod(d32, a32, N); SHOW(d32); f_mulh(d32, a32, b32, N); SHOW(d32); puts("");
}
