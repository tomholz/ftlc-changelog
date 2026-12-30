#include <cstdio>
template <class T> struct A { T v; A(T); int f(); };
using AI = A<int>;
template <> AI::A(int x) : v(x * 2) {}
int main() { AI a(4); printf("%d\n", a.v); }
