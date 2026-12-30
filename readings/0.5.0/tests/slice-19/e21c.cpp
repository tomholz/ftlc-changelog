#include <cstdio>
template <class T> struct Box {};
template <class T, class U> struct A { static constexpr int v = 0; };
template <class T> struct A<T, Box<decltype(T::x)>> { static constexpr int v = 1; };
template <class T> struct A<T, decltype(T::x)*> { static constexpr int v = 2; };
struct I { int x; };
int main() {
    std::printf("%d %d %d %d\n", A<I, Box<int>>::v, A<I, Box<long>>::v, A<I, int*>::v, A<I, long*>::v);
}
