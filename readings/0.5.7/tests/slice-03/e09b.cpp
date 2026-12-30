#include <cstdio>
struct V { int x = 3; };
struct M : virtual V { int x = 4; };
struct L : M {};
struct R : virtual V {};
struct D : R, L { int get() { return x; } };
struct U : virtual V { using V::x; };
struct D2 : U, R { int get() { return x; } };
struct D3 : L, R { using M::x; };
struct R2 : virtual V {};
struct D4 : D3, R2 { int get() { return x; } };
int main() { D d; D2 e; D4 f; std::printf("%d %d %d %d %d\n", d.x, d.get(), e.get(), f.x, f.get()); }
