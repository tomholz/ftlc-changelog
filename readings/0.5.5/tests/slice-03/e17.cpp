#include <cstdio>
struct S { static int v; static int f() { return 4; } };
int S::v = 3;
int S() { return 9; }
int main() { std::printf("%d %d %d\n", S::v, S::f(), S()); int S = 1; std::printf("%d %d\n", S::v, S); }
