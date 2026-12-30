#include <cstdio>
template <class T> struct A { struct B { struct C; }; struct Z; };
template <> struct A<int>::Z { int q = 4; };
template <> struct A<int>::B::C { int v = 7; };
int main() { A<int>::B::C c; A<int>::Z z; printf("%d %d\n", c.v, z.q); }
