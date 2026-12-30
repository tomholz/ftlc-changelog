#include <cstdio>
struct S {
    int v = 0;
    S() {}
    explicit S(const S&) : v(1) {}
    template <class T> S(T&&) : v(2) {}
};
S make(S& s) { return static_cast<S&&>(s); }
int take(S s) { return s.v; }
int main() { S a; const S c; S b = static_cast<S&&>(a); S d = c; std::printf("%d %d %d %d\n", b.v, d.v, take(a), make(a).v); }
