#include <cstdio>
#include <utility>
template <class T, class U> struct Fn { static constexpr int v = 0; };
template <class T> struct Fn<T, decltype(T() + 1)(int)> { static constexpr int v = 1; };
template <class T, class U> struct Arr { static constexpr int v = 0; };
template <class T> struct Arr<T, decltype(T() + 1)[3]> { static constexpr int v = 1; };
template <class T, class U> struct Ref { static constexpr int v = 0; };
template <class T> struct Ref<T, const decltype(T() + 1)&> { static constexpr int v = 1; };
template <class T, class U = void> struct Al { static constexpr int v = 0; };
template <class T> using always_void = void;
template <class T> struct Al<T, always_void<decltype(std::declval<T>().size())>> { static constexpr int v = 1; };
template <class T, int N> struct Num { static constexpr int v = 0; };
template <class T> struct Num<T, sizeof(decltype(T() + 1))> { static constexpr int v = 1; };
template <class T, class U> struct Own { static constexpr int v = 0; };
template <class T, class U> struct Box {};
template <class T> struct Own<T, Box<T, decltype(T() + 1)>> { static constexpr int v = 1; };
template <class T, class U> struct Mem { static constexpr int v = 0; };
template <class T> struct Mem<T, decltype(T::x)> { static constexpr int v = 1; };
struct X { int x; };
struct V { void size(); };
int main() {
    std::printf("fn %d %d %d\n", Fn<char, int(int)>::v, Fn<double, int(int)>::v, Fn<double, double(int)>::v);
    std::printf("arr %d %d %d\n", Arr<char, int[3]>::v, Arr<double, int[3]>::v, Arr<double, double[3]>::v);
    std::printf("ref %d %d %d\n", Ref<char, const int&>::v, Ref<double, const int&>::v, Ref<double, const double&>::v);
    std::printf("al %d %d\n", Al<V>::v, Al<int>::v);
    std::printf("num %d %d %d\n", Num<char, 4>::v, Num<double, 4>::v, Num<double, 8>::v);
    std::printf("own %d %d %d\n", Own<char, Box<char, int>>::v, Own<double, Box<double, int>>::v, Own<double, Box<double, double>>::v);
    std::printf("mem %d %d %d\n", Mem<X, int>::v, Mem<X, long>::v, Mem<V, int>::v);
}
