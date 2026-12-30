#include <cstdio>
template <class T> struct A;
template <> struct A<char> { int m; int f() { return m; } int call(int (A::*q)(), int A::*p) { return (this->*q)() * 10 + this->*p; } int go() { return call(&A<char>::f, &A<char>::m); } };
template <class T> struct A<T*> { int m; int f() { return 1; } int call(int (A::*q)()) { return (this->*q)(); } int A::*mp() { return &A<T*>::m; } int go() { return call(&A<T*>::f) + this->*mp(); } };
int main() { A<char> a{3}; A<int*> b{4}; printf("%d %d\n", a.go(), b.go()); }
