#include <cstdio>
template <class T> struct A { int v; A(int); };
using AI = A<int>;
template <> AI::A(int n) : v(n + 1) {}
int main() { A<int> a(4); std::printf("%d\n", a.v); }
