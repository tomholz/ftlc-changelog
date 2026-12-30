#include <cstddef>
#include <cstdio>
template <class T> constexpr bool ti = requires(std::byte b) { std::to_integer<T>(b); };
template <class T> constexpr bool sh = requires(std::byte b, T t) { b << t; b >>= t; };
enum E { one = 1 };
int main() { std::printf("%d%d %d%d%d\n", ti<int>, ti<double>, sh<int>, sh<double>, sh<E>); }
