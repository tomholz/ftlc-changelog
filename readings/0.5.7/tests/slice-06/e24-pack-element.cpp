#include <cstdio>
#include <tuple>
#include <utility>
template <int N> struct I { static constexpr int v = N; };
template <class S> struct Mk;
template <int... K> struct Mk<std::integer_sequence<int, K...>> { using type = std::tuple<I<K>...>; };
using T = Mk<std::make_integer_sequence<int, 3000>>::type;
int main() { std::printf("%d\n", std::tuple_element_t<2999, T>::v); }
