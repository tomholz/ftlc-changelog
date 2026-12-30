#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) int f(int x) { return x * 3 + 1; }
__attribute__((noinline)) int g(int x) { return x ^ 21; }
__attribute__((noinline)) int pick(int x, int y) {
    switch (x) {
        case 0: return f(y) + 1;
        case 1: return g(y + 1) * 2;
        case 2: return f(y + 2) + 3;
        case 3: return g(y + 3) * 4;
        case 4: return f(y + 4) + 5;
        case 5: return g(y + 5) * 6;
        case 6: return f(y + 6) + 7;
        case 7: return g(y + 8) + 7;
        case 8: return f(y + 9) + 8;
        case 9: return g(y + 7) * 8;
        default: return 0;
    }
}
int main(int argc, char **argv) {
    unsigned s = 0;
    for (int i = 0; i < 10000; i++) s += pick(i % 10 == 3 ? i / 10 % 10 : 7, i);
    printf("%u\n", s);
}
