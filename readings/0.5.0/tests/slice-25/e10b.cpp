#include <cstdio>
template <class T, int B> using V [[gnu::vector_size(B)]] = T;
template <class T, int B> int bad() {
    int n = 0;
    for (int base = 0; base < 256; base += B)
        for (int c = 0; c < 8; ++c) {
            V<T, B> v;
            for (int k = 0; k < B; ++k) v[k] = T(base + k);
            V<T, B> l = v << c, r = v >> c, m = v * (v + T(c));
            for (int k = 0; k < B; ++k)
                n += l[k] != T(v[k] << c) || r[k] != T(v[k] >> c) || m[k] != T(v[k] * T(v[k] + c));
        }
    return n;
}
int main() {
    std::printf("%d %d %d %d\n", bad<signed char, 16>(), bad<unsigned char, 16>(), bad<signed char, 32>(), bad<unsigned char, 32>());
}
