#include <cstdio>
template <class T, class U = void> struct A { static constexpr int v = 0; };
template <class T> struct A<T, decltype(void(T::x))> { static constexpr int v = 1; };
template <class T> struct A<T, decltype(void(T::y))> { static constexpr int v = 2; };
struct I { int x; };
struct J { int y; };
struct N {};
int main() { std::printf("%d %d %d\n", A<I>::v, A<J>::v, A<N>::v); }
