#include <cstdio>
struct E {};
int p(E&) { return 1; }
int p(...) { return 3; }
template <class T> int t(T&, int) { return 1; }
int t(...) { return 3; }
struct M {
    template <class T> static int s(E&, T) { return 1; }
    static int s(...) { return 3; }
};
template <class F> int c(F& f) { return f(); }
template <class T> int all(T) {
    auto l = [] { return 1; };
    using L = decltype(l);
    return p(T{}) * 1000 + p(({ T e; e; })) * 100 + t(L(l), 1) * 10 + M::s(T{}, 1);
}
int main() {
    std::printf("%d %d %d %d %d\n", p(E{}), p(({ E e; e; })), t([] {}, 1), M::s(E{}, 1), M::s(({ E e; e; }), 1));
    std::printf("%d\n", all(E{}));
}
