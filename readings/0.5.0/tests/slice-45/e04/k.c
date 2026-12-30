typedef unsigned char u8;
__attribute__((noinline)) void expand01(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] >> (i & 7) & 1; }
__attribute__((noinline)) void expandff(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] & (1 << (i & 7)) ? 255 : 0; }
__attribute__((noinline)) void expandmsb(u8* d, const u8* bits, int n) { for (int i = 0; i < n; ++i) d[i] = bits[i >> 3] >> (7 - (i & 7)) & 1 ? 'x' : '.'; }
