#include <cstdio>
struct S { static int f(int) noexcept { return 1; } int f(char) { return 2; } };
int main() { int (*p)(int) = &S::f; std::printf("%d\n", p(1)); }
