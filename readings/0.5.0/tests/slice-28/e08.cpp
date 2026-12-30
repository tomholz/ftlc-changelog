#include <concepts>
#include <cstdio>
template <int N> struct Odd { static constexpr bool value = N % 2 != 0; };
template <int N> requires(Odd<N>::value) struct Box { using type = int; };
template <class T> struct Wrap { static constexpr int size = sizeof(T); };
template <class T> concept Small = Odd<Wrap<T>::size + 1>::value && requires(T t) { { t + 1 } -> std::same_as<int>; };
template <Small T> struct Cell { using type = T; };
template <class T, class U> struct S { static constexpr int v = 0; };
template <class T> struct S<T, Box<3>> { static constexpr int v = 1; };
template <class T> struct S<T, typename Cell<int>::type> { static constexpr int v = 2; };
template <class T> struct S<T*, Cell<T>> { static constexpr int v = 3; };
int main() { std::printf("%d %d %d %d\n", S<int, Box<3>>::v, S<int, int>::v, S<int*, Cell<int>>::v, S<int, char>::v); }
