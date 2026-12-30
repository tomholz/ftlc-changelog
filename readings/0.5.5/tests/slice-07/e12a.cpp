#include <cstdio>
template <class A, class B> struct Pair {};
template <class... A> struct O {
    template <class... X> struct S { static constexpr int v = 0; };
    template <class... B> struct S<Pair<A, B>...> { static constexpr int v = 1; };
};
template <class... T> struct K { static constexpr int v = 0; };
template <class... T> struct K<const T...> { static constexpr int v = 2; };
int main() {
    std::printf("%d%d %d%d\n", O<int, char>::S<Pair<int, long>, Pair<char, long>>::v,
                O<int, char>::S<Pair<char, long>, Pair<int, long>>::v, K<const int, const char>::v, K<const int, char>::v);
}
