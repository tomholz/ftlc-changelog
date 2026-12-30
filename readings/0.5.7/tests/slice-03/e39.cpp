#include <cstdio>
template <class T> int id() { static int n = 0; return ++n; }
template <class F> int seen(F) { return id<F>(); }
struct S {
    int a = seen([] { return 1; });
    int (*f)() = [] { static int n = 0; return ++n; };
    S() {}
    S(int) {}
    S(char) {}
};
int main() { S x, y(1), z('c'); x.f(); y.f(); std::printf("%d %d %d %d\n", x.a, y.a, z.a, z.f()); }
