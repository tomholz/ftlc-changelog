#include <cstdio>
template <class T> int f(T* p, int);
int g() { int x = 0; return f(&x, 1); }
template <class U> int f(U, int) { return 1; }
template <class V> int f(V*, int) { return 2; }
int main() { std::printf("%d\n", g()); }
