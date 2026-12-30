#include <cstdio>
template <class T> struct A { struct B { struct C; }; };
template <class T> struct A<T>::B::C { T v; };
template <> struct A<int>::B { struct C; int k = 1; };
struct A<int>::B::C { int v = 7; };
int main() { A<int>::B::C c; printf("%d\n", c.v); }
