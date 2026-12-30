// Partial specializations whose arguments have a parenthesised ">" are different ones.
#include <cstdio>
template <class T, bool B> struct A { static constexpr int v = 0; };
template <class T> struct A<T*, (sizeof(int) > 9)>;
template <class T> struct A<T*, (sizeof(int) > 1)> { static constexpr int v = 1; };
template <class T> concept Complete = requires { sizeof(T); };
int main() { std::printf("%d %d %d\n", Complete<A<int*, true>>, Complete<A<int*, false>>, Complete<A<int, false>>); }
