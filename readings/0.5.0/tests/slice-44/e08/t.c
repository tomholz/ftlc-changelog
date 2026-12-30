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

#define G __attribute__((noinline))
G s32 f_two16(const s16* a, const s16* b, long n) { s32 s = 0, t = 0; for (long i = 0; i < n; i++) s += a[i] * b[i], t += a[i] * a[i]; return s ^ t; }
G u64 f_sum16(const u16* a, const u8* b, long n) { u64 s = 0; for (long i = 0; i < n; i++) s += (u32)(a[i] * 3 + b[i]); return s; }
G s64 f_dots(const s32* a, const s16* b, long n) { s64 s = 0; for (long i = 0; i < n; i++) s += (s64)a[i] * b[i]; return s; }
G s32 f_rec(const s16* a, long n) { s32 s = 0; for (long i = 0; i < n; i++) s += a[2*i] * a[2*i+1]; return s; }
G u32 f_or(const u8* a, const u16* b, long n) { u32 x = 0; for (long i = 0; i < n; i++) x ^= a[i] * 5u + b[i]; return x; }
static u8 a8[N]; static s16 a16[2*N], b16[N]; static s32 a32[N];
int main(void) {
    fill(a8, sizeof a8); fill(a16, sizeof a16); fill(b16, sizeof b16); fill(a32, sizeof a32); for (int i = 0; i < 2*N; i++) a16[i] /= 16;
    printf("%d %llu %lld %d %u\n", f_two16(a16, b16, N), (unsigned long long)f_sum16((u16*)a16, a8, N), (long long)f_dots(a32, b16, N), f_rec(a16, N), f_or(a8, (u16*)a16, N));
}
