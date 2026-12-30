#include <cstdio>
template <class T> struct S {
    int k;
    template <class U> S(U) : k(1) {}
    template <class U> int get(U) { return 2; }
    int get(long, int) { return 5; }
};
template <> template <> S<int>::S(long v) : k(int(v) + 10) {}
template <> template <> int S<int>::get(char) { return 3; }
int main() { S<int> a(1), b(5L); S<char> c(5L); std::printf("%d %d %d %d %d\n", a.k, b.k, c.k, a.get(1), a.get('c')); }
