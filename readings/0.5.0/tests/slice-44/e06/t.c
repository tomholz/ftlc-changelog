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

static const char digits[] = "0123456789abcdef";
static const u32 tab[256] = { 3, 1, 4, 1, 5, 9, 2, 6, [100] = 77, [200] = 1234567, [255] = 9 };
F f_hex(char* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = digits[a[i] & 15]; }
F f_gather(u32* d, const u32* a, const u32* b, long n) { for (long i = 0; i < n; i++) d[i] = ((tab[a[i] & 255] ^ b[i]) * 5 + (a[i] >> 8)) ^ (b[i] << 3) ^ (a[i] + 9); }
static u8 a8[N]; static char d8[N]; static u32 a32[N], b32[N], d32[N];
int main(void) {
    fill(a8, sizeof a8); fill(a32, sizeof a32); fill(b32, sizeof b32); a32[0] = 200;
    f_hex(d8, a8, N); SHOW(d8); f_gather(d32, a32, b32, N); SHOW(d32); puts("");
}
