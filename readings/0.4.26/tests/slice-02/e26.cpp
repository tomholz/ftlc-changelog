#include <cstdio>
#include <type_traits>
enum class E { a, b };
template <class T> int f() { return -1; }
template <auto... V> int f() { return (0 + ... + (int)std::is_same_v<decltype(V), E>); }
template <int> struct I {};
template <E... es> int g() { return f<(E)(1 - (int)es)...>(); }
int main() { printf("%d\n", g<E::a, E::b>()); }
