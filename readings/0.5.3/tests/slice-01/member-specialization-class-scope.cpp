#include <cstdio>
struct S {
    struct In { int v; };
    template <class T> int f(In, T) { return 0; }
    template <class T> int f(In, T*) { return 1; }
    template <class T> int g(T, In) { return 0; }
};
template <> int S::f(In i, long) { return i.v; }
template <> int S::g(int, In i) { return i.v + 1; }
template <class T> struct C { struct In { int v; }; int h(In, int) { return 0; } int h(In, long) { return 1; } };
template <> int C<int>::h(In i, long) { return i.v + 2; }
int main() { S s; C<int> c; std::printf("%d %d %d\n", s.f(S::In{7}, 1L), s.g(1, S::In{7}), c.h(C<int>::In{7}, 1L)); }
