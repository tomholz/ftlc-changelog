#include <cstdio>
int missing(int);
int real(int x) { return x + 1; }
int other(int x) { return x + 2; }
struct Table { int (*f)(int); };
inline int never(int x) { Table t{missing}; return t.f(x); }
template <class T> int unused(T x) { int (*p)(T) = missing; return p(x); }
int main(int argc, char**) {
    int (*q)(int) = argc > 5 ? other : real;
    std::printf("%d\n", q(1));
}
