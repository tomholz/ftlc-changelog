#include <cstdio>
__attribute__((noinline)) int pick(int x, int y) {
    int r;
    if (x == 0) r = 5;
    else {
        int t = x * y;
        if (x == 1) r = 8;
        else {
            int u = t + y;
            if (x == 2) r = 3;
            else if (x == 3) r = 60;
            else if (x == 4) r = 71;
            else r = u;
        }
    }
    return r;
}
__attribute__((noinline)) int arms(int x, int y) {
    int r = 0, q = 1;
    switch (x) {
        case 0: r = 5; break;
        case 1: r = 9, q = 3; break;
        case 2: r = 70, q = 8; break;
        case 3: r = 2, q = 6; break;
        default: r = x * y; if (r & 1) q = r + 5; else q = r; break;
    }
    return r * 100 + q;
}
int main() {
    for (int x = -1; x < 7; ++x) std::printf("%d %d ", pick(x, 3), arms(x, 5));
    std::puts("");
}
