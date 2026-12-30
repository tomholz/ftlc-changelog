#include <cstdio>
#include <type_traits>
template <class T> struct Bad { Bad() noexcept(false) { static_assert(sizeof(T) == 1, "instantiated"); } };
template <class T> T make() { static_assert(sizeof(T) == 1, "make instantiated"); return T{}; }
template <class T> struct H { T v = make<T>(); H(T t) : v(t) {} };
int main() { H<int> h(3); printf("%d\n", h.v); }
