#include <cstdio>
int F();
struct F { static int v; struct In { int k = 6; }; static int f() { return 4; } };
int F::v = 3;
int F() { return 9; }
namespace N { struct S { static const int v = 5; struct In { int k = 7; }; }; int S() { return 8; } int in() { S::In i; return i.k + S::v; } }
int main() { F::In i; N::S::In j; std::printf("%d %d %d %d\n", F::v + F::f(), i.k, j.k + N::S::v, N::in() + N::S()); }
