#include <cstdio>
#include <initializer_list>
typedef unsigned long long u64;
#define N [[gnu::noinline]]
N u64 maxu(const u64* p, long n) { u64 s = 0; for (long i = 0; i < n; ++i) s = p[i] > s ? p[i] : s; return s; }
N u64 minu(const u64* p, long n, u64 s) { for (long i = 0; i < n; ++i) s = p[i] < s ? p[i] : s; return s; }
int main() {
    static u64 v[300];
    u64 r = 3;
    int bad = 0;
    for (int t = 0; t < 10; ++t) {
        for (u64& x : v) r = r * 6364136223846793005ull + 1442695040888963407ull, x = r ^ r >> 31;
        for (long n : {1, 3, 4, 8, 15, 16, 17, 20, 31, 33, 300}) {
            u64 a = 0, b = t % 2 ? ~0ull : 1ull << 62, c = b;
            for (volatile long i = 0; i < n; i = i + 1) a = v[i] > a ? v[i] : a, c = v[i] < c ? v[i] : c;
            bad += maxu(v, n) != a;
            bad += minu(v, n, b) != c;
        }
    }
    printf("wrong results: %d\n", bad);
}
