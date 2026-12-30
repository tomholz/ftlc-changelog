#include <stdio.h>
__attribute__((noinline)) unsigned run(const unsigned char *code, int n, unsigned x) {
    for (int i = 0; i < n; i++) {
        switch (code[i & 63]) {
        case 0: x ^= 1001; x *= 3; break;
        case 1: x ^= 1002; x -= 77; break;
        case 2: x ^= 1003; x += x >> 3; break;
        case 3: x ^= 1004; x = ~x * 5; break;
        case 4: x ^= 1005; x -= x << 4; break;
        case 5: x ^= 1006; x *= 9; break;
        default: x ^= 1007; break;
        }
    }
    return x;
}
int main(void) {
    static unsigned char code[64];
    for (int i = 0; i < 64; i++) code[i] = i % 16 == 3 ? 4 : i % 32 == 9 ? 2 : i == 40 ? 0 : 5;
    printf("%u\n", run(code, 1000000, 7));
    return 0;
}
