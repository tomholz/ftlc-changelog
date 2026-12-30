#include <cstdio>
template <int N> struct K { static constexpr int n = N; };
template <const int* P> struct D { K<*P> k; K<P[1] + 1> j; };
constexpr int arr[] = {5, 6};
template <class T> struct E { static constexpr T v[2] = {T(3), T(4)}; K<v[1]> k; K<*v> l; };
int main() { D<arr> d; E<int> e; std::printf("%d %d %d %d\n", d.k.n, d.j.n, e.k.n, e.l.n); }
