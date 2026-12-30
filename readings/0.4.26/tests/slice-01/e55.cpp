#include <cstdio>
#include <utility>
template <class A> struct Box { A a; };
struct Two { Two(Box<int>, Box<char>&&) {} };
template <class T, class... A> constexpr bool makes = __is_constructible(T, Box<A>...);
template <class T, class... A> constexpr bool makes_ref = __is_constructible(T, Box<A>&&...);
int main() { std::printf("%d %d %d\n", makes<Two, int, char>, makes_ref<Two, int, char>, makes<Two, int>); }
