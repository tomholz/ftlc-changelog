#include <cstdio>
struct M {
    M() {}
    M(const M&) { std::puts("copy"); }
    M(M&&) { std::puts("move"); }
};
int main() {
    int (*f)(M) = [](M m) { M n(static_cast<M&&>(m)); return 1; };
    int (*g)(M) = [](auto m) { return 2; };
    std::printf("%d\n", f(M()));
    std::printf("%d\n", g(M()));
}
