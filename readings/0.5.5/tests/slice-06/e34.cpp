// An explicit call of a conversion function named through an alias of a reference type.
#include <cstdio>
struct A {
    int v = 1, w = 2;
    operator int&() { return v; }
    operator const int&() { return w; }
    operator int&&() { return static_cast<int&&>(w); }
};
using R = int&; using CR = const int&; using RR = int&&;
int main() { A a; std::printf("%d %d", a.operator R(), a.operator CR()); int&& r = a.operator RR(); std::printf(" %d\n", r); }
