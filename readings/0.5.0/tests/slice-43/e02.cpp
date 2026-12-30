#include <cstdio>
// The value of the inner loop's end test is also added to the sum: 63 times per inner loop.
__attribute__((noinline)) long sum(const int (*a)[64]) {
    long s = 0;
    for (long i = 0; i < 100; ++i) {
        long j = 0;
        bool more;
        do {
            int v = a[i][j];
            ++j;
            more = j < 64;
            s += v + (long)more;
        } while (more);
    }
    return s;
}
int a[100][64];
int main() { std::printf("%ld\n", sum(a)); }
