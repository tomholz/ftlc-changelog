#include <cstdio>
struct S { using a = int; using b = long; };
template <class T> int f(typename T::b);
int g() { return f<S>(1L); }
template <class U> int f(typename U::a) { return 1; }
template <class V> int f(typename V::b) { return 2; }
int main() { std::printf("%d\n", g()); }
