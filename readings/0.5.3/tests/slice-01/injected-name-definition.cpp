#include <cstdio>
template <class T> struct A { struct In { int g(); }; int f(); A(); int x; };
template <class T> A<T>::A::A() : x(3) {}
template <class T> int A<T>::A::f() { return x; }
template <class T> int A<T>::A::In::g() { return 4; }
int main() { A<int> a; A<int>::In i; std::printf("%d %d\n", a.f(), i.g()); }
