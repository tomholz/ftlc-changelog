#include <cstdio>
#include <initializer_list>
#include <utility>
template <class T> struct Wrap { using type = std::initializer_list<T>; };
struct S {
    int n;
    template <class T = int> S(typename Wrap<T>::type l) : n(100 + (int)l.size()) {}
    S(int, int) : n(2) {}
};
struct R {
    int n;
    template <class T> R(std::initializer_list<T>&& l, int k = 7) : n((int)l.size() * 10 + k) {}
};
int main() { S a{1, 2}; R r{1, 2, 3}; std::printf("%d %d\n", a.n, r.n); }
