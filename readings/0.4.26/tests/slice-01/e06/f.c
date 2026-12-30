#include <stdint.h>
#include <stdio.h>
__attribute__((noinline)) uint64_t f(uint64_t *p, uint64_t n) {
    uint64_t k = 0x9E3779B97F4A7C15ull;
    uint64_t a = p[0] ^ k, b = p[1], c = p[2], d = p[3], e = p[4], g = p[5], h = p[6], i = p[7], j = p[8], l = p[9], m = p[10], o = p[11];
    for (uint64_t x = 0; x < n; ++x) {
        a += b ^ x; b += c * d; c ^= d + e; d += e ^ g; e += g * h; g ^= h + i; h += i ^ j; i += j * l; j ^= l + m; l += m ^ o; m += o * a; o ^= a + b;
    }
    p[0] = a; p[1] = b; p[2] = c; p[3] = d; p[4] = e; p[5] = g; p[6] = h; p[7] = i; p[8] = j; p[9] = l; p[10] = m;
    return o ^ k;
}
int main(int c, char **v) { uint64_t p[12] = {c, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}; printf("%llx\n", (unsigned long long)f(p, c * 3)); }
