/* Arithmetic on the members of small records, a different operation for each member. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
#define N __attribute__((noinline))
struct P3 { short x, y, z; };
struct P5 { u8 a, b, c, d, e; };
N void f_short3(struct P3 *restrict d, const struct P3 *restrict s, long n) {
    for (long i = 0; i < n; i++) {
        d[i].x = (short)(s[i].x + s[i].y); d[i].y = (short)(s[i].y - s[i].z); d[i].z = (short)(s[i].z ^ s[i].x);
    }
}
N void f_byte3(u8 *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++) {
        d[3*i] = (u8)(s[3*i] + s[3*i+2]); d[3*i+1] = (u8)(s[3*i+1] ^ s[3*i]); d[3*i+2] = (u8)(s[3*i+2] - s[3*i+1]);
    }
}
N void f_byte5(u8 *restrict d, const struct P5 *restrict s, long n) {
    for (long i = 0; i < n; i++) d[i] = (u8)(s[i].a + s[i].c - s[i].e);
}
N void f_pack565(unsigned short *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++) d[i] = (unsigned short)((s[3*i] >> 3) << 11 | (s[3*i+1] >> 2) << 5 | s[3*i+2] >> 3);
}
static short sbuf[1024], dbuf[1024];
static unsigned h = 7;
static void sum(void) { for (int i = 0; i < 1024; i++) h = h * 31 + (unsigned short)dbuf[i]; memset(dbuf, 0, sizeof dbuf); }
int main(void) {
    for (int i = 0; i < 1024; i++) sbuf[i] = (short)(i * 1237 + (i >> 5));
    static const long len[] = {0, 1, 31, 64, 101, 250};
    for (int k = 0; k < 6; k++) {
        f_short3((struct P3 *)dbuf, (const struct P3 *)sbuf, len[k]); sum();
        f_byte3((u8 *)dbuf, (const u8 *)sbuf, len[k]); sum();
        f_byte5((u8 *)dbuf, (const struct P5 *)sbuf, len[k]); sum();
        f_pack565((unsigned short *)dbuf, (const u8 *)sbuf, len[k]); sum();
        printf("%u\n", h);
    }
    return 0;
}
