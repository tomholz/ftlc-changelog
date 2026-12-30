#include <cstdio>
template <auto V> struct X { static constexpr int k = 0; };
template <class T, T* P> struct X<P> { static constexpr int k = sizeof(T); };
int i; char c;
template <class T, T V> struct Y { static constexpr int k = 0; };
template <class U, U* P> struct Y<U*, P> { static constexpr int k = sizeof(U); };
int main() { std::printf("%d %d %d\n", X<&i>::k, X<&c>::k, Y<int*, &i>::k); }
