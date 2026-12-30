#include <cstdio>
template <int N> struct I { static constexpr int v = N; };
constexpr int f(int a = 3 > 2) { return a + 5; }
template <class T> constexpr int g(int a = sizeof(T) > 2) { return a + 8; }
int main() { std::printf("%d %d\n", I<f()>::v, I<g<int>()>::v); }
