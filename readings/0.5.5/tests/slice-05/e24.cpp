#include <cstdio>
struct T { int id; T(int i) : id(i) {} T(const T& o) : id(o.id + 1) {} ~T() { printf("~%d ", id); id = -1; } };
void thrower(const T&, T) { throw 1; }
struct C {
    T a, b;
    template <class X> C(X x) : a(1), b(2) {
        T c(3);
        struct L { T m{5}; void f() { T d(40); thrower(T(41), T(42)); } L() { T e(50); if (m.id == 6) thrower(m, m); } L(int) : m(6) { thrower(T(60), m); } };
        try { L().f(); } catch (int) { printf("| "); }
        try { L l(1); } catch (int) { printf("| "); }
        auto g = [&] { T h(70); thrower(T(71), c); };
        try { g(); } catch (int) { printf("| "); }
        if (x) throw 2;
    }
};
int main() { try { C c(1); } catch (int) { puts("end"); } }
