#include <cstdio>
#include <type_traits>
#include <utility>
struct M {
    int n = 0;
    M() = default; M(const M&) = default;
    M& operator=(const M&) = delete;
    template <class T, class = std::enable_if_t<!std::is_const_v<std::remove_reference_t<T>> && !std::is_lvalue_reference_v<T>>> M& operator=(T&& o) { n = o.n + 100; return *this; }
};
struct H { M m; int k = 1; };
struct HA { M m[2]; };
struct HB : M { };
int main() {
    printf("%d %d %d\n", std::is_move_assignable_v<H>, std::is_move_assignable_v<HB>, std::is_copy_assignable_v<H>);
    H a, b; b.m.n = 5; b.k = 9; a = std::move(b);
    HA c, d; d.m[1].n = 7; c = std::move(d);
    HB e, f; f.n = 1; e = std::move(f);
    printf("%d %d %d %d %d\n", a.m.n, a.k, c.m[0].n, c.m[1].n, e.n);
}
