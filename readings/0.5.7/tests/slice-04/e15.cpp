// The builtin behind std::is_implicit_lifetime.
#include <cstdio>
struct A { int x; };
struct B { B(); B(const B&); ~B(); };
int main() { std::printf("%d %d %d\n", __builtin_is_implicit_lifetime(int), __builtin_is_implicit_lifetime(A), __builtin_is_implicit_lifetime(B)); }
