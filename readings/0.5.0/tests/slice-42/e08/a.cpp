#include <cstdio>
#include <initializer_list>
typedef unsigned char u8;
[[gnu::noinline]] void blend(u8* d, const u8* a, const u8* b, long n) {
    for (long i = 0; i < n; ++i) d[i] = (a[i] * 77 + b[i] * 179 + 128) >> 8;
}
int main() {
    static u8 a[600], b[600], d[600];
    unsigned r = 5;
    for (int i = 0; i < 600; ++i) r = r * 1103515245u + 12345u, a[i] = u8(r >> 16), b[i] = u8(r >> 24);
    int bad = 0;
    for (long n : {0, 1, 8, 15, 16, 17, 31, 32, 33, 47, 48, 64, 95, 96, 100, 500}) {
        blend(d, a, b, n);
        for (volatile long i = 0; i < n; i = i + 1) bad += d[i] != ((a[i] * 77 + b[i] * 179 + 128) >> 8);
    }
    printf("wrong elements: %d\n", bad);
}
