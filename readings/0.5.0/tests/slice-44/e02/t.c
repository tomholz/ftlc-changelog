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

F f_gray(u8* d, const u8* s, long n) { for (long i = 0; i < n; i++) d[i] = (u8)((s[3*i] * 77 + s[3*i+1] * 150 + s[3*i+2] * 29) >> 8); }
F f_mix(s16* d, const s16* s, long n) { for (long i = 0; i < n; i++) { int l = s[2*i], r = s[2*i+1]; d[2*i] = (s16)((l * 3 + r) >> 2); d[2*i+1] = (s16)((l - r) >> 1); } }
F f_split(s16* d, const s16* s, long n) { for (long i = 0; i < n; i++) d[i] = (s16)((s[2*i] + s[2*i+1]) >> 1); }
typedef struct { s32 x, y, z, w; } R;
F f_field(s32* d, const R* s, long n) { for (long i = 0; i < n; i++) d[i] = s[i].x * 3 + (s[i].z ^ s[i].w); }
static u8 s8b[4*N], d8[4*N]; static s16 s16b[2*N], d16[N], m16[2*N]; static R r[N]; static s32 d32[N];
int main(void) {
    fill(s8b, sizeof s8b); fill(s16b, sizeof s16b); fill(r, sizeof r);
    f_gray(d8, s8b, N); SHOW(d8); f_mix(m16, s16b, N); SHOW(m16); f_split(d16, s16b, N); SHOW(d16); f_field(d32, r, N); SHOW(d32); puts("");
}
