#include <cstdio>
template <class T> struct A { int f() { return T::nope; } };
using P = decltype(&A<int>::f);
template <class T> int g(T t) { return t.nope; }
using Q = decltype(&g<int>);
int other();
int main() { std::printf("%d %d %d\n", (int)(sizeof(P) > 0), (int)(sizeof(Q) > 0), other()); }
