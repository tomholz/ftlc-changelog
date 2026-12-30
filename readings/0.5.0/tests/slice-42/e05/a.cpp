#include <cstdio>
#include <initializer_list>
typedef unsigned char u8;
typedef unsigned short u16;
#define N [[gnu::noinline]]
N void avg8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = (a[i] + b[i] + 1) >> 1; }
N void avg16(u16* d, const u16* a, const u16* b, long n) { for (long i = 0; i < n; ++i) d[i] = (a[i] + b[i] + 1) >> 1; }
N void shr8(u8* d, const u8* a, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] >> 3; }
N void shl8(u8* d, const u8* a, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] << 2; }
N void mul8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] * b[i]; }
N void sel8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] > 200 ? b[i] : a[i]; }
N void both8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = (a[i] >= 'a' && a[i] <= 'z') ? a[i] - 32 : b[i]; }
N void max8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] > b[i] ? a[i] : b[i]; }
N void sels16(short* d, const short* a, const short* b, long n) { for (long i = 0; i < n; ++i) d[i] = a[i] <= b[i] ? 0 : a[i]; }
N void blend8(u8* d, const u8* a, const u8* b, long n) { for (long i = 0; i < n; ++i) d[i] = (a[i] * 77 + b[i] * 179 + 128) >> 8; }
static u8 a[1100], b[1100], d[1100];
int main() {
    unsigned r = 5;
    for (int i = 0; i < 1100; ++i) r = r * 1103515245u + 12345u, a[i] = u8(r >> 16), b[i] = i % 5 ? u8(r >> 24) : a[i];
    const u16 *a2 = (const u16*)a, *b2 = (const u16*)b;
    u16* d2 = (u16*)d;
    int bad = 0;
    for (long n : {0, 1, 8, 15, 16, 17, 31, 32, 33, 47, 48, 64, 95, 96, 100, 500}) {
#define CHECK(call, dst, want) call; for (volatile long i = 0; i < n; i = i + 1) bad += (dst) != (want)
        CHECK(avg8(d, a, b, n), d[i], (a[i] + b[i] + 1) >> 1);
        CHECK(avg16(d2, a2, b2, n), d2[i], (a2[i] + b2[i] + 1) >> 1);
        CHECK(shr8(d, a, n), d[i], a[i] >> 3);
        CHECK(shl8(d, a, n), d[i], u8(a[i] << 2));
        CHECK(mul8(d, a, b, n), d[i], u8(a[i] * b[i]));
        CHECK(sel8(d, a, b, n), d[i], a[i] > 200 ? b[i] : a[i]);
        CHECK(both8(d, a, b, n), d[i], (a[i] >= 'a' && a[i] <= 'z') ? a[i] - 32 : b[i]);
        CHECK(max8(d, a, b, n), d[i], a[i] > b[i] ? a[i] : b[i]);
        CHECK(sels16((short*)d, (const short*)a, (const short*)b, n), (short)d2[i], (short)a2[i] <= (short)b2[i] ? 0 : (short)a2[i]);
        CHECK(blend8(d, a, b, n), d[i], (a[i] * 77 + b[i] * 179 + 128) >> 8);
    }
    printf("wrong elements: %d\n", bad);
}
