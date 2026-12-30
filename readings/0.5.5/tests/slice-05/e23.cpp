#include <cstdio>
int main() {
    static int n = 100;
    constexpr int c = 50;
    using T = int;
    int fn(int);
    struct L {
        int f(int n) { return n; }
        int g(int c) { return c; }
        int h(int fn) { return fn; }
        int i(int T) { return T; }
        static int both() { return n + c; }
        L(int n = 4) : v(n) {}
        int v;
    };
    printf("%d %d %d %d %d %d\n", L().f(1), L().g(2), L().h(3), L().i(5), L().v, L::both());
}
