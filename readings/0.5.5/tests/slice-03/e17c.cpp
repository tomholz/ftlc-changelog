#include <cstdio>
int F();
struct F { static int v; struct In { int k = 6; }; static int f() { return 4; } };
int F::v = 3;
int F() { return 9; }
namespace N { struct S { static const int v = 5; }; int S() { return 8; } }
int main() { F::In i; std::printf("%d %d %d\n", F::v + F::f() + F(), i.k, N::S::v + N::S()); }
