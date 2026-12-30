#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
void nonzero8(u8*, const u8*, long); void above8(u8*, const u8*, long); void below8(u8*, const signed char*, long);
static u8 in[4000], out[500]; static unsigned h = 1;
static void mix(void) { for (int i = 0; i < 500; ++i) h = h * 31 + out[i]; memset(out, 0, sizeof out); }
int main() {
    for (int i = 0; i < 4000; ++i) in[i] = (u8)(i % 5 ? i * 37 + i / 256 : 0);
    for (long n = 0; n < 480; n += 7) { nonzero8(out, in, n); mix(); above8(out, in, n); mix(); below8(out, (signed char*)in, n); mix(); }
    printf("%08x\n", h);
}
