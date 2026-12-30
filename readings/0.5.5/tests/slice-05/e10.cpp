#include <cstdio>
struct B { void f(int) {} static int sf(int) { return 1; } void g(int) {} };
struct D : B {
    using B::f; using B::g; using B::sf;
    void f(char*) { puts("char*"); }
    static int sf(char*) { return 3; }
private:
    void f(char) {}
    static int sf(char) { return 2; }
};
struct E : D { using D::B::g; };
int main() {
    D d; void (D::*p)(char*) = &D::f; (d.*p)(nullptr);
    int (*q)(char*) = &D::sf; int (*r)(char*) = d.sf; int (*s)(char*) = D::sf;
    printf("%d %d %d\n", q(0), r(0), s(0));
}
