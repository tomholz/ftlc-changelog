#include <cstdio>
template <class T> struct K { static constexpr int v = 0; };
template <template <class...> class C, class... A> struct K<C<A...>> { static constexpr int v = 1; };
template <template <template <class> class...> class C, template <class> class... A>
struct K<C<A...>> { static constexpr int v = 2; };
template <class T> struct X {};
template <template <class> class Q> struct Y {};
int main() { std::printf("%d %d %d\n", K<int>::v, K<X<int>>::v, K<Y<X>>::v); }
