#include <cstdio>
#include <initializer_list>
struct S {
    int n;
    template <class T> S(std::initializer_list<T> l) : n(100 + (int)l.size()) {}
    S(int, int) : n(2) {}
};
int f(S s) { return s.n; }
struct H { S s; H() : s{4, 5, 6} {} };
int main() { S* p = new S{1, 2}; S* a = new S[2]{{1, 2}, {3, 4, 5}}; std::printf("%d %d %d %d %d\n", p->n, a[0].n, a[1].n, f({1, 2}), H().s.n); }
