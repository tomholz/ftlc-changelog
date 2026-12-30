#include <cstdio>
struct B { int a; };
struct D : B { int b; };
struct S { static inline D d{{3}, 4}; static inline const D e = {{5}, 6}; };
int main() { printf("%d %d %d %d\n", S::d.a, S::d.b, S::e.a, S::e.b); }
