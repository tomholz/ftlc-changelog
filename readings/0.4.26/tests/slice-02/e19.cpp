#include <cstdio>
struct S { int v; int f() & { return 1; } int f() && { return 2; } };
struct T : S { T& operator+=(int k) { v += k; return *this; } };
template <class A> int g(A& a) { int i = 0; return (i++, a.s).f() * 10 + (void(), a.s).f(); }
struct H { S s; };
int main() {
    H h{}; T t{}; S a[2]{}; S* p = a;
    printf("%d %d %d %d\n", g(h), (t += 2).f(), (p++, *p).f(), (p = a, p[1]).f());
}
