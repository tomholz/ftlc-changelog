#include <cstdio>
// d[i] reads a[] both forwards and backwards; d overlaps only the part read forwards.
[[gnu::noinline]] void f(int* d, const int* a, long n, long k) {
    for (long i = 0; i < n; ++i) d[i] = a[i] + a[k - i];
}
int main() {
    int v[400], w[400];
    for (int i = 0; i < 400; ++i) v[i] = w[i] = i % 7;
    f(v + 1, v, 100, 390);
    for (long i = 0; i < 100; ++i) {
        volatile int s = w[i] + w[390 - i];
        w[i + 1] = s;
    }
    int bad = 0;
    for (int i = 0; i < 400; ++i) bad += v[i] != w[i];
    printf("wrong elements: %d\n", bad);
}
