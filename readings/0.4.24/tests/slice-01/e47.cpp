#include <cstdio>
struct K { int v; };
struct A { K k; int n; };
struct B { K k; const char *p; };
int f(A) { return 1; }
int f(B) { return 2; }
int main() { std::printf("%d\n", f({K{1}, "s"})); }
