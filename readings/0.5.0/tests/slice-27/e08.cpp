// A partial specialization declared through an alias and defined with the type spelled out.
#include <cstdio>
template <class T> using ptr = T*;
template <class T> struct A { static constexpr int v = 1; };
template <class T> struct A<ptr<T>>;
template <class T> struct A<T*> { static constexpr int v = 2; };
int main() { std::printf("%d %d\n", A<int>::v, A<int*>::v); }
