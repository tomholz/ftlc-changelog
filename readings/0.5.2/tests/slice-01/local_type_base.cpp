#include <cstdio>
struct B { struct T { char c[9]; }; template <class U> struct V { char c[5]; }; };
struct D : B {
    struct Inner : B {
        int g() { struct T { int v; }; T x{4}; T(y); y.v = 1; return x.v + y.v; }
    };
    int f() {
        struct T { int v; };
        { using T = short; T(z) = 2; if (z != 2) return -1; }
        struct V { int v; };
        T(x){3}; V(w){5}; const T* p = &x; T (*q) = &x;
        return p->v + q->v + w.v + T{1}.v + (int)sizeof(T);
    }
};
int main() { D d; D::Inner i; std::printf("%d %d\n", d.f(), i.g()); }
