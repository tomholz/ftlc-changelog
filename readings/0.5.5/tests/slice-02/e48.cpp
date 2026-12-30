#include <cstdio>
struct S { int a = 1; const int c = 2; operator int&() { return a; } operator const int&() const { return c; } operator int() { return 3; } };
using R = int&; using CR = const int&;
int main() { S s; s.operator R() = 7; printf("%d %d %d\n", s.a, s.operator CR(), s.operator int()); }
