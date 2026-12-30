#include <stdio.h>
__attribute__((noinline)) int f(int x) { return x * 3 + 1; }
__attribute__((noinline)) int g(int x) { return x ^ 21; }
static const unsigned char kind[16] = {0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0};
__attribute__((noinline)) int pick(unsigned x, int y) {
    switch (kind[x & 15]) {
        case 0: return f(y) + 1;
        case 1: return g(y + 1) * 2;
        case 2: return f(y + 2) + 3;
        case 3: return g(y + 3) * 4;
        case 4: return f(y + 4) + 5;
        case 5: return g(y + 5) * 6;
        case 6: return f(y + 6) + 7;
        case 7: return g(y + 8) + 7;
        default: return 0;
    }
}
int main(void) {
    unsigned s = 0;
    for (int i = 0; i < 10000; i++) s += pick(i * 7u, i);
    printf("%u\n", s);
}
