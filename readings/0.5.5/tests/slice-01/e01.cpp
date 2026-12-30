// A tail call to a function whose name merely contains "setjmp".
#include <cstdio>
[[gnu::noinline]] int after_setjmp_count(int n) { return n + 1; }
[[gnu::noinline]] int step(int n) { [[clang::musttail]] return after_setjmp_count(n); }
int main() { std::printf("%d\n", step(41)); }
