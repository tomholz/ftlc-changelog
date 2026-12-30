#include <cstddef>
#include <cstdio>
#include <type_traits>
struct S { char a; int b; };
struct Z { int z; };
template <class T, class = void> struct P { static constexpr int v = 0; };
template <class T> struct P<T, std::enable_if_t<offsetof(T, b) == 4>> { static constexpr int v = 1; };
int main() { printf("%d %d\n", P<S>::v, P<Z>::v); }
