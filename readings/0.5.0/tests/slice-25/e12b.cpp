#include <cstdio>
#include <utility>
constexpr int raw(unsigned seed, int k, int n) {
    unsigned per = seed / 8 % 5, x = seed * 2654435761u + unsigned(k) * 40503u;
    x ^= x >> 13, x *= 0x5bd1e995u, x ^= x >> 15;
    switch (seed % 8) {
        case 0: return int(x % unsigned(2 * n));
        case 1: return int(x % unsigned(n));
        case 2: return k + (x & 1 ? n : 0);
        case 3: return (k + int(per) + 1) % (2 * n);
        case 4: return (k ^ int(per)) + (k & 1 ? n : 0);
        case 5: return k / 2 + (k & 1 ? n : 0) + int(per % 2) * n / 2;
        case 6: return (k + n / 2) % n + int(per % 2) * n;
        default: return x % 5 ? int((x >> 8) % unsigned(2 * n)) : -1;
    }
}
constexpr int index_of(unsigned seed, int k, int n) {
    int i = raw(seed, k, n);
    return i < 0 ? i : i % (2 * n);
}
template <class T, int B, unsigned S, class V, int... K>
[[gnu::noinline]] int one(const V& a, const V& b, std::integer_sequence<int, K...>) {
    constexpr int n = B / int(sizeof(T));
    V r = __builtin_shufflevector(a, b, index_of(S, K, n)...);
    int bad = 0;
    for (int k = 0; k < n; ++k)
        if (int i = index_of(S, k, n); i >= 0 && r[k] != (i < n ? a[i] : b[i - n])) bad = 1;
    return bad;
}
template <class T, int B, unsigned... S> int all(std::integer_sequence<unsigned, S...>) {
    constexpr int n = B / int(sizeof(T));
    typedef T V __attribute__((vector_size(B)));
    V a, b;
    for (int k = 0; k < n; ++k) a[k] = T(k + 1), b[k] = T(k + 1 + n);
    return (one<T, B, S>(a, b, std::make_integer_sequence<int, n>{}) + ...);
}
template <class T> void both() {
    std::make_integer_sequence<unsigned, 80> s;
    std::printf("%d %d\n", all<T, 16>(s), all<T, 32>(s));
}
int main() { both<signed char>(), both<short>(), both<int>(), both<long>(), both<float>(), both<double>(); }
