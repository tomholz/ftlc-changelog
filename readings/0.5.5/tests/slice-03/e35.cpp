#include <cstdio>
#include <type_traits>
struct M {
    int v = 0;
    M() = default;
    M(const M&) = default;
    M& operator=(const M&) = delete;
    template <class T> M& operator=(T&& o) { v = o.v + 100; return *this; }
};
struct H { M m; };
int main() {
    std::printf("%d\n", (int)std::is_move_assignable_v<H>);
    H a, b; b.m.v = 1; a = static_cast<H&&>(b);
    std::printf("%d\n", a.m.v);
}
