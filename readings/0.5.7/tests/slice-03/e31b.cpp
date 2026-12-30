#include <cstdio>
template <class T> concept Small = sizeof(T) <= 4;
struct S {
    template <class T> requires Small<T> static int f(T) { return 1; }
    template <class T> requires(!Small<T>) static int f(T) { return 2; }
};
int main() {
    int (*a)(long) = &S::f<long>;
    int (*b)(long) = S::f<long>;
    std::printf("%d %d\n", a(1), b(1));
}
