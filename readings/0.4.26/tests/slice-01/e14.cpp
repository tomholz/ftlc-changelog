#include <cstdio>
struct W { int v; explicit W(int a, int b) : v(a + b) {} };
struct S { int k; W w; };
int main() { S s{.k = 1, .w{2, 3}}; std::printf("%d %d\n", s.k, s.w.v); }
