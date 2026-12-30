#include <cstdio>
struct A { int x; };
struct B { B(int) {} ~B() {} };
int main() { std::printf("%d %d %d\n", __builtin_is_implicit_lifetime(A), __builtin_is_implicit_lifetime(B), __builtin_is_implicit_lifetime(int[2])); }
