#include <cstdio>
struct S { int v = 5; operator int&() { return v; } operator int() const { return 1; } };
using R = int&;
int main() { S s; s.operator R() = 8; std::printf("%d\n", s.v); }
