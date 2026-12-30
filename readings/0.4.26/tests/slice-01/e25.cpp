#include <cstdio>
struct S { enum { X = 3, Y = 4 }; enum E { Z = 5 }; };
using S::X;
int main() { using S::Y; using S::Z; std::printf("%d %d %d\n", (int)X, (int)Y, (int)Z); }
