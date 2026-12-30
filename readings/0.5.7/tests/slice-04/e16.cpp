// A noexcept function as argument of a partial specialization written for plain function pointers.
#include <cstdio>
template <auto F> struct X { static const int v = 0; };
template <class R, class... A, R (*F)(A...)> struct X<F> { static const int v = 1 + int(sizeof...(A)); };
int f(int) noexcept { return 0; }
int g(int, int) { return 0; }
int main() { std::printf("%d %d\n", X<f>::v, X<g>::v); }
