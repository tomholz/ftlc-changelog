#include <climits>
#include <cstdio>
// Search with a caller-given bound that is far larger than the array.
__attribute__((noinline)) long find(const int* a, long n, int k) {
    for (long i = 0; i < n; ++i)
        if (a[i] == k) return i;
    return -1;
}
int data[4096];
int main() {
    data[1000] = 7;
    std::printf("%ld\n", find(data, 4096, 7));
    std::printf("%ld\n", find(data, LONG_MAX, 7));
}
