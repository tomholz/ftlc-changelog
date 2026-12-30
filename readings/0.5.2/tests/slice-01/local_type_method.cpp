#include <cstdio>
struct S {
    int T() { return 7; }
    int f() {
        using T = short;
        T(x);
        x = 5;
        return x + (int)sizeof x;
    }
};
int main() { S s; std::printf("%d\n", s.f() + s.T()); }
