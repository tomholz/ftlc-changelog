#include <cstdio>
template <class T, class U> struct A { static constexpr int v = 0; };
template <class T> struct A<T, decltype(T::x)> { static constexpr int v = 1; };
struct I { int x; };
struct N {};
int main() { std::printf("%d %d %d\n", A<I, int>::v, A<I, long>::v, A<N, int>::v); }
