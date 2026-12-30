#include <cstdio>
struct S { int v; };
enum E { a, b = 6 };
auto f() -> struct S { return {5}; }
auto g() -> enum E { return b; }
int main() { printf("%d %d\n", f().v, (int)g()); }
