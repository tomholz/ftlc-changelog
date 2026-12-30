#include <cstdio>
int f(int) { return 1; }
namespace N {
int g() { int f(int); return f(0); }
int f(int) { return 2; }
}
int main() { std::printf("%d\n", N::g()); }
