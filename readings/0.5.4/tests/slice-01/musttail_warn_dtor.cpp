#include <cstdio>
struct D { int* p; ~D() { ++*p; } };
int n;
__attribute__((noinline)) int g(int x) { return x + n; }
__attribute__((noinline)) int f(int x) { D d{&n}; [[clang::musttail]] return g(x); }
int main() { std::printf("%d %d\n", f(1), n); }
