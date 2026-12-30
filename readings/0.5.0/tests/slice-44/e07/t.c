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

F f_s16tof(float* d, const s16* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] * (1.0f / 32768); }
F f_u32tof(float* d, const u32* a, long n) { for (long i = 0; i < n; i++) d[i] = (float)a[i]; }
F f_s64tod(double* d, const s64* a, long n) { for (long i = 0; i < n; i++) d[i] = (double)a[i]; }
F f_u64tod(double* d, const u64* a, long n) { for (long i = 0; i < n; i++) d[i] = (double)a[i]; }
F f_ftou8(u8* d, const float* a, long n) { for (long i = 0; i < n; i++) { float v = a[i] * 255.0f + 0.5f; d[i] = (u8)(int)(v < 0 ? 0 : v > 255 ? 255 : v); } }
F f_dtof(float* d, const double* a, const float* b, long n) { for (long i = 0; i < n; i++) d[i] = (float)(a[i] * b[i]); }
F f_bits(u32* d, const float* a, long n) { for (long i = 0; i < n; i++) { union { float f; u32 u; } v = { a[i] }; d[i] = (v.u >> 23 & 255) - 127; } }
static s16 a16[N]; static u32 a32[N], du[N]; static s64 a64[N]; static float f1[N], df[N]; static double dd[N], d1[N]; static u8 d8[N];
int main(void) {
    fill(a16, sizeof a16); fill(a32, sizeof a32); fill(a64, sizeof a64);
    a64[0] = INT64_MIN; a64[1] = INT64_MAX; a64[2] = -1; a64[3] = 9007199254740993; a32[1] = 0xFFFFFFFF; a32[2] = 0x1000001;
    for (int i = 0; i < N; i++) f1[i] = (float)(i - 40) / 128, d1[i] = i * 1.1;
    f_s16tof(df, a16, N); SHOW(df); f_u32tof(df, a32, N); SHOW(df); f_s64tod(dd, a64, N); SHOW(dd); f_u64tod(dd, (u64*)a64, N); SHOW(dd);
    f_ftou8(d8, f1, N); SHOW(d8); f_dtof(df, d1, f1, N); SHOW(df); f_bits(du, f1, N); SHOW(du); puts("");
}
