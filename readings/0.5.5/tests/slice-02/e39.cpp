#include <cstdio>
struct E { int operator()(int) { return 1; } }; struct G { };
struct A : E { G g; int& r; };
struct B : E, G { const char* s; double d; };
int n = 4; double next() { return n; }
int main() { A a{{}, {}, n}; a.r = 7; B* b = new B{{}, {}, "x", next()}; B c[2] = {{{}, {}, "p", next()}, {{}, {}, "q", 2}}; auto l = [](B q) { return q.d; }; printf("%d %s %.0f %s %.0f %d\n", n, b->s, b->d, c[1].s, l({{}, {}, "z", next()}), a(1)); }
