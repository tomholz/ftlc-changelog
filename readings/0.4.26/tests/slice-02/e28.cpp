#include <cstdio>
#include <type_traits>
#include <tuple>
namespace my {
template <class T> concept is_integral = sizeof(T) == 1;
template <class T> concept tuple = sizeof(T) == 1;
template <class T> int f(T) { return std::is_integral<T>::value + 2 * std::is_integral<T>{} + (int)std::tuple_size<std::tuple<T>>::value * 4; }
int g() { return std::get<0>(std::tuple<int>(9)); }
}
int main() { printf("%d %d\n", my::f(5), my::g()); }
