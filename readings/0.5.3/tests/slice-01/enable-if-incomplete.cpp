#include <cstdio>
#include <type_traits>
template <class T> struct Bad { static_assert(sizeof(T) == 0, "completed"); };
template <class T> std::enable_if_t<sizeof(T) == 4, Bad<T>>* f(T) { return nullptr; }
template <class T> typename std::enable_if<sizeof(T) == 4, Bad<T>&>::type g(T);
int main() { std::printf("%d %d\n", f(1) == nullptr, (int)std::is_reference_v<decltype(g(1))>); }
