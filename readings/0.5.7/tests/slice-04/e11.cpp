// An alias template of another class drops a function template from overload resolution.
#include <cstdio>
#include <type_traits>
struct D { template <class T> using need = typename std::enable_if<std::is_integral<T>::value, int>::type; };
template <class T, D::need<T> = 0> int f(T) { return 1; }
int f(...) { return 2; }
struct C {
    template <class T> static D::need<T> g(T) { return 3; }
    static int g(...) { return 4; }
};
int main() { std::printf("%d %d %d %d\n", f(1), f(1.5), C::g(1), C::g(1.5)); }
