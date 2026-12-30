#include <cstdio>
inline namespace { int f(int) { return 1; } }
int f(long) { return 2; }
namespace n { int call() { return f(1) * 10 + f(1L); } }
inline namespace { template <class T> int g(T) { return 3; } }
int g(int) { return 4; }
int main() { std::printf("%d %d %d %d\n", f(1), f(1L), n::call(), g(1)); }
