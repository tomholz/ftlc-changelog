#include <cstdio>
template <int N> struct K { static constexpr int n = N; };
struct M { static constexpr int v[2] = {3, 4}; static constexpr const int* p = v; };
template <class T> K<T::v[1]> f(T) { return {}; }
template <class T> K<*T::p> g(T) { return {}; }
template <const int* P> K<*P + P[1]> h(K<P[0]>) { return {}; }
constexpr int arr[] = {5, 6};
int main() { std::printf("%d %d %d\n", f(M()).n, g(M()).n, h<arr>(K<5>()).n); }
