#include <cstdio>
template <class T> struct S { int f(); static int g(); };
template <> int S<int>::f();
template <> int S<int>::g();
int other();
int main() { S<int> s; std::printf("%d %d %d\n", s.f(), S<int>::g(), other()); }
