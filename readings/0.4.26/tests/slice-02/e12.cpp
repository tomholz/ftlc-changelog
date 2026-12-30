#include <cstdio>
struct S { static int f(long long p) { return (int)p + 1; } int v; int m(long a) { return v + (int)a; } };
int k(S* s, long a) { return s->v * (int)a; }
int main() {
    void* d = (void*)&S::f;
    int (*g)(long) = (int (*)(long))d;
    void* e = (void*)&k;
    int (*h)(S*, long) = (int (*)(S*, long))e;
    int (S::*volatile mp)(long) = &S::m;
    S s{5};
    printf("%d %d %d\n", g(41), h(&s, 3), (s.*mp)(4));
}
