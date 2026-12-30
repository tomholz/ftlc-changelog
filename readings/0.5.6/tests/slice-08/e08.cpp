#include <type_traits>
#include <cstdio>
enum class A { x }; enum B { y };
template <template <class> class P, class T> int ask() { return P<T>::value; }
struct D : std::is_scoped_enum<A> {};
int main() { std::printf("%d %d %d\n", ask<std::is_scoped_enum, A>(), ask<std::is_scoped_enum, B>(), (int)D::value); }
