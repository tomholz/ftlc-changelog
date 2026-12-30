#include <cstdio>
#include <initializer_list>
typedef unsigned u32;
[[gnu::noinline]] unsigned long long dot(const u32* a, const u32* b, long n) {
    unsigned long long s = 0;
    for (long i = 0; i < n; ++i) s += (unsigned long long)a[i] * b[i];
    return s;
}
[[gnu::noinline]] long long sdot(const int* a, const int* b, long n) {
    long long s = 0;
    for (long i = 0; i < n; ++i) s += (long long)a[i] * b[i];
    return s;
}
int main() {
    static u32 a[200], b[200];
    u32 r = 1;
    for (int i = 0; i < 200; ++i) r = r * 1103515245u + 12345u, a[i] = r, b[i] = (r ^ r >> 9) >> 3;
    int bad = 0;
    for (long n : {0, 1, 4, 7, 8, 9, 15, 16, 17, 100, 200}) {
        unsigned long long w = 0;
        long long x = 0;
        for (volatile long i = 0; i < n; i = i + 1) w += (unsigned long long)a[i] * b[i], x += (long long)(int)a[i] * (int)b[i];
        bad += dot(a, b, n) != w;
        bad += sdot((const int*)a, (const int*)b, n) != x;
    }
    printf("wrong results: %d\n", bad);
}
