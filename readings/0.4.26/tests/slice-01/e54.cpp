#include <cstdio>
template <class T, class U = int> int f(T*, U = 0) { return 1; }
template <class T, class U = int> int f(T, U* = nullptr) { return 2; }
struct S { template <class T, class U = int> int h(T*, U = 0) { return 1; } template <class T, class U = int> int h(T, U* = nullptr) { return 2; } };
int main() { int x = 0; std::printf("%d %d\n", f(&x), S{}.h(&x)); }
