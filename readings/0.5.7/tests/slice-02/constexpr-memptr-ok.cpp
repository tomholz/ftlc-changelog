#include <cstdio>
struct S { int a, b; int f() { return b; } };
template <int S::* P> int get(S& s) { return s.*P; }
int main() {
    constexpr int S::* p = &S::b;
    constexpr int (S::* q)() = &S::f;
    static_assert(p != nullptr && p == &S::b);
    static_assert(q != nullptr && q == &S::f);
    S s{1, 2};
    auto l = [](S& t) { return get<p>(t) + (t.*q)(); };
    printf("%d\n", l(s));
}
