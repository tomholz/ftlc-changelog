// An alias template that is a decltype of an expression whose type depends on the argument in different ways.
#include <cstdio>
template <int N> struct num {};
char pick(...);
int pick(int);
template <class T> using plus = decltype(T{} + 1);
template <class T> using picked = decltype(pick(T{}));
template <class T> using size = decltype(num<sizeof(T)>{});
template <class T> using cond = decltype(sizeof(T) > 4 ? nullptr : (int*)nullptr);
template <class T, class U> struct m { static constexpr int v = 2; };
template <class T> struct m<T*, plus<T>> { static constexpr int v = 1; };
template <class T> struct m<T&, picked<T>> { static constexpr int v = 1; };
template <class T> struct m<T[], size<T>> { static constexpr int v = 1; };
template <class T> struct m<T[1], cond<T>*> { static constexpr int v = 1; };
template <class T> int f(T, plus<T>*) { return 1; }
int f(...) { return 2; }
struct Y {};
int main() {
    std::printf("%d %d %d %d\n", m<char*, int>::v, m<double*, double>::v, m<double*, int>::v, m<Y&, char>::v);
    std::printf("%d %d %d %d\n", m<int&, int>::v, m<int[], num<4>>::v, m<char[], num<4>>::v, m<int[1], int**>::v);
    std::printf("%d %d %d\n", f(1.0, (double*)0), f(1.0, (int*)0), f(Y{}, (int*)0));
}
