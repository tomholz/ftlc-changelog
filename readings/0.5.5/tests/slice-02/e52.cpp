#include <cstdio>
#include <type_traits>
template <class T> auto tw(T x) { return x * 2; }
template <class T> auto wrap = tw<T>;
int main() { auto p = tw<int>; auto& q = tw<double>; static_assert(std::is_same_v<decltype(tw<char>), int(char)>); static_assert(std::is_same_v<decltype(&tw<double>), double (*)(double)>); std::is_same<decltype(p), int (*)(int)> s; printf("%d %.1f %d %d\n", p(4), q(1.5), s.value, wrap<int>(3)); }
