#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) long work(const int *a, int n) {
    long s = 0;
    for (int i = 0; i < n; i++) {
        int v = a[i];
        if (v % 7 == 0) s += v * 3L; else if (v % 5 == 1) s ^= v; else if (v > 900) s -= a[v % n]; else s++;
        if (s > 1000000) s /= 3;
    }
    return s;
}
int main(void) {
    static int a[1000];
    for (int i = 0; i < 1000; i++) a[i] = (i * 37) % 1000;
    long t = 0;
    for (int k = 0; k < 50; k++) t += work(a, 1000);
    printf("%ld\n", t);
    return 0;
}
