#include <new>
struct Q { int v; Q(int x) : v(x) { if (x > 5) throw 3; } };
int other() {
    Q* volatile q = new (std::nothrow) Q(5); int r = q->v; delete q;
    try { q = new (std::nothrow) Q(9); } catch (int e) { r += e; }
    return r;
}
