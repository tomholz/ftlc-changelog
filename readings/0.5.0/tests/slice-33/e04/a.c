/* Bitmap to bytes, and bytes to bitmap. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
#define N __attribute__((noinline))
N void f_expand(u8 *restrict d, const u8 *restrict bits, int n) {
    for (int i = 0; i < n; i++) d[i] = (bits[i >> 3] >> (i & 7)) & 1 ? 255 : 0;
}
N void f_mask(u8 *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++)
        d[i] = (u8)((s[8*i] > 99) | (s[8*i+1] > 99) << 1 | (s[8*i+2] > 99) << 2 | (s[8*i+3] > 99) << 3
                  | (s[8*i+4] > 99) << 4 | (s[8*i+5] > 99) << 5 | (s[8*i+6] > 99) << 6 | (s[8*i+7] > 99) << 7);
}
static u8 s[1024], d[1024];
static unsigned sum(void) { unsigned h = 7; for (int i = 0; i < 1024; i++) h = h * 31 + d[i]; memset(d, 0, 1024); return h; }
int main(void) {
    for (int i = 0; i < 1024; i++) s[i] = (u8)(i * 7 + (i >> 5));
    static const int len[] = {0, 1, 31, 64, 101, 128};
    for (int k = 0; k < 6; k++) {
        f_expand(d, s, len[k] * 8); printf("%u ", sum());
        f_mask(d, s, len[k]); printf("%u\n", sum());
    }
    return 0;
}
