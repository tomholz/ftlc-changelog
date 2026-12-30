#include <cstdio>
template <class T> concept Small = sizeof(T) <= 4;
struct S {
    template <class T> requires Small<T> static int f(T) { return 1; }
    template <class T> requires(!Small<T>) static int f(T) { return 2; }
    template <class T> static int g(T*) { return 3; }
    template <class T> static int g(T) { return 4; }
};
template <class F> int call(F f, long v) { return f(v); }
int main() {
    int (*a)(int) = &S::f<int>;
    int (*b)(long) = &S::f<long>;
    int (*d)(int) = S::g<int>;
    int (*e)(int*) = S::g<int>;
    std::printf("%d %d %d %d %d\n", a(1), b(1), call(S::f<long>, 1), d(1), e(nullptr));
}
