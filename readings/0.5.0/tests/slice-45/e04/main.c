#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
void expand01(u8*, const u8*, int); void expandff(u8*, const u8*, int); void expandmsb(u8*, const u8*, int);
static u8 in[100], out[800]; static unsigned h = 1;
static void mix(void) { for (int i = 0; i < 800; ++i) h = h * 31 + out[i]; memset(out, 0, sizeof out); }
int main() {
    for (int i = 0; i < 100; ++i) in[i] = (u8)(i * 37 + i / 3);
    for (int n = 0; n < 700; n += 3) {
        expand01(out, in, n); mix(); expandff(out, in, n); mix(); expandmsb(out, in, n); mix();
        memcpy(out, in, 100); expand01(out + 9, out, n); mix();
    }
    printf("%08x\n", h);
}
