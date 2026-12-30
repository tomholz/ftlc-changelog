#include <cstdio>
struct S {
    int T = 7;
    int f() {
        struct T { int v; };
        T x{3};
        T* p = &x;
        return p->v;
    }
};
int main() { S s; std::printf("%d\n", s.f() + s.T); }
