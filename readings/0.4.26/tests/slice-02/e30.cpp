#include <cstdio>
template <class... T> struct S {
    int n;
    S(T... a);
    static int sum(T... a);
    template <class U> struct In { static int cnt(T... a); };
};
template <class... T> S<T...>::S(T... b) : n((0 + ... + b)) { n += 100 * (int)sizeof...(b); }
template <class... T> int S<T...>::sum(T... z) { return (0 + ... + z) + 10 * (int)sizeof...(z); }
template <class... T> template <class U> int S<T...>::In<U>::cnt(T... q) { return (int)sizeof...(q); }
int main() { S<int, int> s(1, 2); printf("%d %d %d\n", s.n, S<int, int, int>::sum(1, 2, 3), S<int, int>::In<char>::cnt(1, 1)); }
