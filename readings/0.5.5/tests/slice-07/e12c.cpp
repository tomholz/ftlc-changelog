#include <cstdio>
template <class A, class B> struct Pair {};
template <class... A> struct O {
    template <class... X> struct S { static constexpr int v = 0; };
    template <class... B> struct S<Pair<A, B>...> { static constexpr int v = 1; };
};
int main() { std::printf("%d\n", O<int, char>::S<Pair<int, long>, Pair<char, long>>::v); }
