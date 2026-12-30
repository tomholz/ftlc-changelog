#include <cstdio>
template <int N> concept Big = N > 2;
template <int N> requires Big<N> constexpr int big = N;
template <int N> struct A { static constexpr int v = N; };
template <int N> A<big<N>> make() { return {}; }
template <int N> auto twice(A<N>) -> A<big<N> * 2> { return {}; }
template <class T> struct Outer { template <int N> requires(N > 1) static constexpr int in = N + sizeof(T); };
template <class T, int N> A<Outer<T>::template in<N>> nest(A<N>, T) { return {}; }
int main() { std::printf("%d %d %d\n", make<5>().v, twice(A<4>{}).v, nest(A<6>{}, 'c').v); }
