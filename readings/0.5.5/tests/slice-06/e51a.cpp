// A partial specialization that is only declared differs from a defined one by its constraint.
#include <cstdio>
template <class T> struct A { static constexpr int v = 0; };
template <class T> requires (sizeof(T) == 1) struct A<T>;
template <class T> requires (sizeof(T) == 4) struct A<T> { static constexpr int v = 4; };
template <class T> concept Complete = requires { sizeof(A<T>); };
int main() { std::printf("%d %d %d\n", Complete<char>, Complete<int>, Complete<short>); }
