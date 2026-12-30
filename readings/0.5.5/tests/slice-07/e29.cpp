#include <cstdio>
__attribute__((noinline)) int pick(int x, int y) {
    int t = y * 7 + x, r;
    switch (x) {
        case 0: r = 11; break;
        case 1: r = 25; break;
        case 2: r = 4; break;
        case 3: r = 93; break;
        case 4: r = 17; break;
        default:
            if (y > 5) return t;
            r = t ^ 3;
    }
    return r;
}
__attribute__((noinline)) int two(int x, int y, int* out) {
    int r = 0, q = 0;
    if (x == 0) r = 5, q = 9;
    else if (x == 1) r = 8, q = 1;
    else if (x == 2) r = 3, q = 77;
    else if (x == 3) r = 60, q = 13;
    else { int t = x * y; r = t; q = t + 1; }
    *out = q;
    return r;
}
int main() {
    long s = 0;
    for (int x = -1; x < 7; ++x)
        for (int y = 3; y < 9; y += 4) {
            int q;
            s = s * 31 + pick(x, y);
            s = s * 31 + two(x, y, &q) + q;
        }
    std::printf("%ld\n", s);
}
