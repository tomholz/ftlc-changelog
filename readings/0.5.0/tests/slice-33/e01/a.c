/* Loops that only move bytes between fixed-size groups. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
#define N __attribute__((noinline))
N void f_rgb_swap(u8 *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++) { d[3*i] = s[3*i+2]; d[3*i+1] = s[3*i+1]; d[3*i+2] = s[3*i]; }
}
N void f_rgb_to_rgba(u8 *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++) { d[4*i] = s[3*i]; d[4*i+1] = s[3*i+1]; d[4*i+2] = s[3*i+2]; d[4*i+3] = 255; }
}
N void f_rgba_to_rgb(u8 *restrict d, const u8 *restrict s, long n) {
    for (long i = 0; i < n; i++) { d[3*i] = s[4*i]; d[3*i+1] = s[4*i+1]; d[3*i+2] = s[4*i+2]; }
}
N void f_planes_to_rgba(u8 *restrict d, const u8 *restrict r, const u8 *restrict g, const u8 *restrict b, const u8 *restrict a, long n) {
    for (long i = 0; i < n; i++) { d[4*i] = r[i]; d[4*i+1] = g[i]; d[4*i+2] = b[i]; d[4*i+3] = a[i]; }
}
N void f_bswap32(unsigned *restrict d, const unsigned *restrict s, long n) {
    for (long i = 0; i < n; i++) { unsigned x = s[i]; d[i] = x << 24 | (x >> 8 & 255) << 16 | (x >> 16 & 255) << 8 | x >> 24; }
}
static u8 s[1024], d[1024];
static unsigned h = 7;
static void sum(void) { for (int i = 0; i < 1024; i++) h = h * 31 + d[i]; memset(d, 0, 1024); }
int main(void) {
    for (int i = 0; i < 1024; i++) s[i] = (u8)(i * 7 + (i >> 5));
    static const long len[] = {0, 1, 31, 64, 101, 250};
    for (int k = 0; k < 6; k++) {
        long n = len[k];
        f_rgb_swap(d, s, n); sum();
        f_rgb_to_rgba(d, s, n); sum();
        f_rgba_to_rgb(d, s, n); sum();
        f_planes_to_rgba(d, s, s + 250, s + 500, s + 750, n); sum();
        f_bswap32((unsigned *)d, (const unsigned *)s, n); sum(); printf("%u\n", h);
    }
    return 0;
}
