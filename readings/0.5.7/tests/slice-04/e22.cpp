// A loop adds a distance between two arrays to an address held in an integer.
#include <cstdio>
static long a[4], b[4];
__attribute__((noinline)) long f(int n) {
    unsigned long s = (unsigned long)a, d = (unsigned long)b - (unsigned long)a;
    long* q = b;
    q[1] = 1;
    int i = 0;
    do s += d; while (++i < n);
    ((long*)s)[1] = 5;
    return q[1];
}
int main(int argc, char**) { std::printf("%ld\n", f(argc)); }
