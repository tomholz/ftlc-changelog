#include <cstdio>
struct A { int a = 1; };
struct B { int b = 2; };
struct D : A, B { int d; D(int k) : d(k) {} };
int main(int argc, char**) {
    D x(10), y(20);
    B &bx = x, &by = y;
    D& r = static_cast<D&>(argc > 1 ? bx : by);
    r.d = 33;
    D& s = static_cast<D&>((argc += 0, bx));
    s.d = 44;
    std::printf("%d %d\n", x.d, y.d);
}
