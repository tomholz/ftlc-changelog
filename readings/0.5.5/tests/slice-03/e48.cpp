#include <cstdio>
template <class T> struct A { T x, y; T get(T (A::*p)) { return this->*p; } T (A::*q); };
int main() { A<int> a{1, 2, &A<int>::y}; std::printf("%d %d\n", a.get(&A<int>::x), a.*(a.q)); }
