#include <cstdio>
int g = 4; struct S { int v; } gs{6};
int main() { int& r = g; const S& s = gs; auto l = [] { r += 1; return r + s.v; }; int a = l(); printf("%d %d\n", a, g); }
