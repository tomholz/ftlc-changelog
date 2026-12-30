#include <cstdio>
struct A { template <class T> static int f(T) { return 1; } };
struct B : A { using A::f; template <class T> static int f(T, T) { return 2; } };
int main() { std::printf("%d %d %d\n", B::f<int>(1), B::f(1), B::f(1, 2)); }
