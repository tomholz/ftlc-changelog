#include <cstdio>
struct S {
    template <class T> int f(T) { return 1; }
    template <class T> int f(T) const { return 2; }
};
template <> int S::f(int) const { return 20; }
template <> int S::f(int) { return 10; }
int main() { S s; const S c; printf("%d %d\n", s.f(1), c.f(1)); }
