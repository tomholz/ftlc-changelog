#include <cstdio>
#include <initializer_list>
struct S {
    int n;
    template <class T> S(std::initializer_list<T> l) : n(100 + (int)l.size()) {}
    S(int, int) : n(2) {}
};
int main() { S a{1, 2}; S b = {1, 2, 3}; S c(1, 2); std::printf("%d %d %d\n", a.n, b.n, c.n); }
