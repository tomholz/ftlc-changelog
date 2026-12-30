// Substitution failure in an alias template that passes a value parameter on, inside other aliases and traits.
#include <cstdio>
#include <type_traits>
template <class T, int N> struct P {};
template <class T> struct P<T, 1> { using type = T; };
template <class T, int N> using P_t = typename P<T, N>::type;
template <class T, int N> using Ref = P_t<T, N>&;
template <class T, int N> using Inner = typename P_t<T, N>::inner;
template <class T, int N> using Cond = std::conditional_t<true, P_t<T, N>, char>;
struct X { using inner = int; };
template <class T, int N, class = void> struct a { static constexpr int v = 2; };
template <class T, int N> struct a<T, N, std::void_t<Ref<T, N>>> { static constexpr int v = 1; };
template <class T, int N, class = Inner<T, N>> int b(int) { return 1; }
template <class T, int N> int b(...) { return 2; }
template <class T, int N, std::enable_if_t<std::is_same_v<P_t<T, N>, X>, int> = 0> int c(int) { return 1; }
template <class T, int N> int c(...) { return 2; }
template <class T, int N> auto d(int) -> decltype(static_cast<P_t<T, N>*>(nullptr), 1) { return 1; }
template <class T, int N> int d(...) { return 2; }
template <class T, int N> concept e = requires { typename Cond<T, N>; P_t<T, N>{}; sizeof(P_t<T, N>); };
int main() {
    std::printf("%d %d %d %d %d\n", a<X, 1>::v, b<X, 1>(0), c<X, 1>(0), d<X, 1>(0), e<X, 1>);
    std::printf("%d %d %d %d %d\n", a<X, 2>::v, b<X, 2>(0), c<X, 2>(0), d<X, 2>(0), e<X, 2>);
}
