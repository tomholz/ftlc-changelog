#include <cstdio>
struct B { int a; };
struct D : B { int b; };
struct P { int x, y; };
struct S { static D d; static P p; static const D e; };
D S::d = {{1}, 2};
P S::p(3, 4);
const D S::e{{5}, 6};
int main() { std::printf("%d %d %d %d %d %d\n", S::d.a, S::d.b, S::p.x, S::p.y, S::e.a, S::e.b); }
