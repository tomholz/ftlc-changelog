#include <cstdio>
template <class T> struct X { static const int v = 1; };
struct C {
    template <class T> struct X { static const int v = 2; };
    int f();
};
int C::f() { return X<int>::v; }
int main() { std::printf("%d %d\n", C().f(), X<int>::v); }
