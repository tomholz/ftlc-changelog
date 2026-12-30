#include <cstdio>
#include <type_traits>
template <class T> struct Bad { static_assert(sizeof(T) == 0, "completed"); };
template <class T> struct Use { using type = std::enable_if_t<sizeof(T) == 4, Bad<T>>*; type p = nullptr; };
template <class T> typename std::enable_if<sizeof(T) == 4, Bad<T>>::type* f(T) { return nullptr; }
int main() { Use<int> u; auto p = f(1); (void)p; std::printf("%d\n", u.p == nullptr); }
