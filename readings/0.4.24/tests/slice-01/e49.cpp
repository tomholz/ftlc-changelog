#include <cstdio>
int f(int) { return 1; }
namespace n { struct X { friend int f(X) { return 2; } }; int g() { return f(3) * 10 + f(X{}); } }
int main() { std::printf("%d\n", n::g()); }
