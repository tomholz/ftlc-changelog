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

F f_space(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] == ' ' || a[i] == '\t' || a[i] == '\n' || a[i] == '\r' || a[i] == '\f' || a[i] == '\v'; }
F f_punct(u8* d, const u8* a, long n) { for (long i = 0; i < n; i++) d[i] = a[i] == ',' || a[i] == ';' || a[i] == '<' || a[i] == '[' || a[i] == '#'; }
static u8 a8[256], d8[256];
int main(void) { for (int i = 0; i < 256; i++) a8[i] = (u8)(i * 7); f_space(d8, a8, 256); SHOW(d8); f_punct(d8, a8, 256); SHOW(d8); puts(""); }
