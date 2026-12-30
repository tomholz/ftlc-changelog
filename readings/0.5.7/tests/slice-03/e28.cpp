#include <cstdio>
struct A { int a = 1; };
struct B { int b = 2; };
struct V : A, B { int v = 3; };
struct D : virtual V { int d = 4; };
struct W : virtual V { long w[4] = {}; };
struct E : D, W { int e = 5; };
int main() {
    static E e;
    try { throw static_cast<D*>(&e); } catch (B* p) { std::printf("B %d %d\n", p->b, p == &e); }
}
