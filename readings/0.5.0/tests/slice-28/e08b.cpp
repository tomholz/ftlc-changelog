#include <cstdio>
#include <type_traits>
template <class... T> struct List {};
template <class A, class B> struct Two {};
template <class L, class M> struct Zip;
template <class... A, class... B> struct Zip<List<A...>, List<B...>> {
    template <class T> static constexpr bool ok = requires { typename List<T, Two<A, B>...>; };
};
template <class T> concept Zips = Zip<List<int, T>, List<int>>::template ok<T>;
template <class T> struct Pick { using type = long; };
template <Zips T> struct Pick<T> { using type = int; };
template <auto P> struct Ptr { static constexpr bool value = P != nullptr; };
template <class T> int probe(T) { return 0; }
template <class T> concept Probed = Ptr<&probe<T>>::value;
template <Probed T> struct Pro { using type = T; };
template <class T, T V> struct Val { static constexpr bool value = V == T(3); };
template <auto N> requires(Val<decltype(N), N>::value) struct Three { using type = char; };
template <class T, class U> struct S { static constexpr int v = 0; };
template <class T> struct S<T, typename Pick<char>::type> { static constexpr int v = 1; };
template <class T> struct S<T, typename Pro<short>::type> { static constexpr int v = 2; };
template <class T> struct S<T, typename Three<3L>::type> { static constexpr int v = 3; };
int main() { std::printf("%d %d %d %d\n", S<int, long>::v, S<int, short>::v, S<int, char>::v, S<int, int>::v); }
