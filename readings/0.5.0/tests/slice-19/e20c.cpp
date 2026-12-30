#include <cstdio>
template <class T> int f(T const*, int);
template <class T> int h(T const*, int);
int g() { const int x = 0; return f(&x, 1) * 10 + h(&x, 1); }
template <class U> int f(U*, int) { return 1; }
template <class V> int f(const V*, int) { return 2; }
template <class V> int h(const V*, int) { return 2; }
template <class U> int h(U*, int) { return 1; }
int main() { std::printf("%d\n", g()); }
