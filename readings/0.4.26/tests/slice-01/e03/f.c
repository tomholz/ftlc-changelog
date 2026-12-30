#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) uint64_t f(uint64_t a, uint64_t b, uint64_t c) {
    unsigned __int128 p = (unsigned __int128)a * b;
    uint64_t hi = p >> 64;
    uint64_t t = hi ^ c;
    t += c >> 3;
    uint64_t lo = a * b;
    return t ^ lo;
}
int main(int c, char **v) { printf("%llx\n", (unsigned long long)f(strtoull(v[0], 0, 0) - c, c + 12345, 99 * c)); }
