#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned u32;
void swap_rb(u8*, const u8*, long); void rgb_to_rgba(u8*, const u8*, long); void rgba_to_rgb(u8*, const u8*, long);
void byteswap(u32*, const u32*, long); void planes(u8*, const u8*, const u8*, const u8*, long);
void split(short*, short*, const short*, long); void mirror(u8*, const u8*, long);
static u32 in[2000], out[2000]; static u32 h = 1;
static void mix(void) { const u8* p = (const u8*)out; for (int i = 0; i < 8000; ++i) h = h * 31 + p[i]; memset(out, 0, sizeof out); }
int main() {
    u8 *s = (u8*)in, *d = (u8*)out;
    for (int i = 0; i < 8000; ++i) s[i] = (u8)(i * 37 + i / 256);
    for (long n = 0; n < 300; n += 7) {
        swap_rb(d, s, n); mix(); rgb_to_rgba(d, s, n); mix(); rgba_to_rgb(d, s, n); mix(); byteswap(out, in, n); mix();
        planes(d, s, s + 1000, s + 3000, n); mix(); split((short*)d, (short*)d + 1000, (short*)s, n); mix(); mirror(d, s, n); mix();
        memcpy(out, in, 4000); swap_rb(d, d, n); mix(); memcpy(out, in, 4000); swap_rb(d + 4, d, n); mix();
        memcpy(out, in, 4000); rgb_to_rgba(d, d + 5, n); mix();
    }
    printf("%08x\n", h);
}
