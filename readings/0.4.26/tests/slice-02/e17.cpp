#include <cstdio>
template <class T> int f(T, long = 0) { return 1; }
template <class T> int f(T*, int = 0) { return 2; }
struct S {
    template <class T> int g(T, long = 0) { return 3; }
    template <class T> int g(T*, int = 0) { return 4; }
};
int main() { int x = 0; printf("%d %d\n", f(&x), S().g(&x)); }
