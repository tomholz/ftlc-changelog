#include <cstdio>
template <class T> struct S {
    int one(T a) const requires requires { a + 1; };
    template <class U> int two(U a) requires(sizeof(a) > 1);
    template <class U> int two(U a) requires(sizeof(a) == 1);
};
template <class T> int S<T>::one(T b) const requires requires { b + 1; } { return int(b) + 1; }
template <class T> template <class U> int S<T>::two(U b) requires(sizeof(b) > 1) { return 2; }
template <class T> template <class U> int S<T>::two(U c) requires(sizeof(c) == 1) { return 1; }
int main() { S<int> s; std::printf("%d %d %d\n", s.one(4), s.two(4), s.two('a')); }
