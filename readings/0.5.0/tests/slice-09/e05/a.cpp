#include <cstdio>
#define NI __attribute__((noinline))
volatile int sink;
NI int run(unsigned char op, int x) {
    switch (op) {
        case 0: sink = x; return x + 1;
        case 1: sink = x * 3; return x * 7;
        case 2: sink = x ^ 9; return x - 4;
        case 3: sink = x + 8; return x / 3;
        case 4: sink = x - 6; return x % 5;
        case 5: sink = x * x; return x ^ 77;
        case 6: sink = ~x; return x << 2;
        case 7: sink = -x; return x >> 1;
        default: return 0;
    }
}
int main() {
    unsigned s = 0;
    for (int k = 0; k < 100000; ++k) s = s * 31 + run(k % 10 ? 5 : k / 10 % 8, k);
    std::printf("%u\n", s);
}
