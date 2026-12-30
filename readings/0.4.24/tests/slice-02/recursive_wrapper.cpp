#include <cstdio>
// always_inline functions that belong to a recursive group, called in unlikely branches.
struct P { const char* s; int depth, sum, n; };
int expr(P& p);
int term(P& p);
[[gnu::always_inline]] inline int nested(P& p, int k) {
    p.depth += k; p.sum ^= p.depth;
    int v = expr(p);
    p.depth -= k; p.n += v;
    return v;
}
[[gnu::noinline]] int term(P& p) {
    char c = *p.s;
    if (__builtin_expect(c == '(', 0)) { ++p.s; int v = nested(p, 1); ++p.s; return v; }
    if (__builtin_expect(c == '[', 0)) { ++p.s; int v = nested(p, 2); ++p.s; return v * 2; }
    if (__builtin_expect(c == '{', 0)) { ++p.s; int v = nested(p, 3); ++p.s; return v * 3; }
    ++p.s;
    return c - '0';
}
[[gnu::noinline]] int expr(P& p) {
    int v = term(p);
    while (*p.s == '+') { ++p.s; v += term(p); }
    return v;
}
int main() { P p{"(1+[2+3])+{4}", 0, 0, 0}; std::printf("%d\n", expr(p)); }
