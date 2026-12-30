#include <cstdio>
struct E {};
struct P { int x; E e; };
E ge; P gp{1, {}};
constexpr int f() { E b; b = ge; return 1; }
constexpr int g() { P p{2, {}}; p.e = gp.e; p.e = ge; return p.x; }
constexpr int h(const E& r) { P p{3, {}}; E a[2]; a[0] = r; p.e = a[0]; return p.x; }
constexpr int a = f(), b = g(), c = h(ge);
int main() { std::printf("%d %d %d\n", a, b, c); }
