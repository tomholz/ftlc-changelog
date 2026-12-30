#include <cstdio>
struct A { int x; }; struct B { B(); B(const B&); ~B(); };
#if !__has_builtin(__builtin_is_implicit_lifetime)
#error no __builtin_is_implicit_lifetime
#endif
int main() { printf("%d %d %d %d\n", __builtin_is_implicit_lifetime(int), __builtin_is_implicit_lifetime(A), __builtin_is_implicit_lifetime(B), __builtin_is_implicit_lifetime(int[3])); }
