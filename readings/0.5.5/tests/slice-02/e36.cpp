#include <cstdio>
struct S { int a, b; void set(const S& o) { S::operator=(o); } S& chain(const S& o) { return S::operator=(o); } };
int main() { S x{1, 2}, y{3, 4}; x.set(y); S z{}; z.chain(x).a++; printf("%d %d %d\n", x.a, x.b, z.a); }
