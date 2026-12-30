#include <cstdio>
template <class T> struct A { int k; };
template <> struct A<int> { template <class U> operator U*() const; template <class U> explicit operator U() const; };
template <class U> A<int>::operator U*() const { static U u = 4; return &u; }
template <class U> A<int>::operator U() const { return U(9); }
int main() { A<int> a; int* p = a; printf("%d %d\n", *p, (int)static_cast<long>(a)); }
