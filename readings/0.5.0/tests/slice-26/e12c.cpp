#include <cstdio>
struct A {
    template <class T> static int f(T, int&) { return 1; }
    static int f(...) { return 2; }
};
template <class T> int g(T, int&) { return 1; }
int g(...) { return 2; }
int main() { std::printf("%d %d\n", A::f(1, 2), g(1, 2)); }
