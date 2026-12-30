#include <cstdio>
struct S { S(int&, const long&) {} };
template <class T, class... A> constexpr bool c = __is_constructible(T, A&...);
template <class T, class... A> constexpr bool d = __is_constructible(T, const A&...);
int main() { printf("%d %d %d\n", c<S, int, long>, d<S, int, long>, c<S, int>); }
