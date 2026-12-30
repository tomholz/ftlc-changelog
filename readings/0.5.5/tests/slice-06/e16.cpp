// References with a constant initializer, used in a lambda that has no capture.
#include <cstdio>
struct P { int a, b; };
static P g{3, 4};
static int n = 7;
int main() {
    P& r = g;
    const int& i = n;
    auto l = [] { r.a = 5; return r.a * 10 + i; };
    std::printf("%d\n", l());
    std::printf("%d\n", g.a);
}
