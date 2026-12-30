// Partial specializations that differ only in their constraints.
#include <concepts>
#include <cstdio>
template <class T> struct A { static constexpr int v = 0; };
template <class T> requires (sizeof(T) == 1) struct A<T>;
template <class T> requires (sizeof(T) == 4) struct A<T>;
template <std::floating_point T> struct A<T>;
template <class T> requires (sizeof(T) == 1) struct A<T> { static constexpr int v = 1; };
template <class T> requires (sizeof(T) == 4) struct A<T> { static constexpr int v = 4; };
int main() { std::printf("%d %d %d\n", A<char>::v, A<int>::v, A<short>::v); }
