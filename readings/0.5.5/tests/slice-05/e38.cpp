#include <cstdio>
struct In { int n; In(int n) : n(n) {} explicit In(const In& o) : n(o.n + 1) {} explicit In(In&& o) : n(o.n + 10) {} };
struct Out { In i; Out(int v) : i(v) {} };
struct Tm { int n; Tm() : n(0) {} template <class T> explicit Tm(const T& t) : n(int(sizeof t)) {} };
struct Der : In { Der() : In(5) {} int z = 1; };
struct Hold { Tm t; Hold(int) {} Hold(const Hold&) = default; };
Out o1(Out& a) { return {a}; }
Der d1(const Der& d) { return {d}; }
Hold h1(Hold& h) { return {h}; }
int main() {
    Out a(1); Out b = {a}; Out c = o1(a); Out m = {static_cast<Out&&>(a)};
    Der d; Der e = d1(d); Der f = {d}; Hold h(1); Hold k = {h};
    printf("%d %d %d %d %d %d %d\n", b.i.n, c.i.n, m.i.n, e.n, f.n, k.t.n, h1(h).t.n);
}
