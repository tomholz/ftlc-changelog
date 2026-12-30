#include <cstdio>
#include <type_traits>
#include <utility>
template <class T> struct Box { static_assert(!std::is_void_v<T>); T v; };
template <class T> struct D : Box<decltype(std::declval<T>() + 1)> { using B = Box<decltype(std::declval<T>() + 1)>; int k = 2; };
template <class T> using X = Box<decltype(std::declval<T>() * 2)>;
template <class T> struct Q { auto f() -> Box<decltype(std::declval<T>() + 1)> { return {}; } Box<decltype(std::declval<T>() + 1)> g() { return Box<decltype(std::declval<T>() + 1)>{}; } };
int main() { D<char> d; X<int> x{3}; Q<int> q; printf("%d %d %d %d\n", d.k, x.v, q.f().v, q.g().v); }
