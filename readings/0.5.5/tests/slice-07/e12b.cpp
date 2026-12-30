#include <cstdio>
template <class T> struct Same { using type = T; };
template <class A, class B> struct Pair {};
template <class... X> struct S { static constexpr int v = 0; };
template <class... T> struct S<Pair<T, typename Same<T>::type>...> { static constexpr int v = 1; };
int main() { std::printf("%d %d\n", S<Pair<int, int>, Pair<char, char>>::v, S<Pair<int, int>, Pair<char, long>>::v); }
