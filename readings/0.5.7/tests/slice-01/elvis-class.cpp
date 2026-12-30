#include <cstdio>
struct R { int v; R(int x) : v(x) {} R(const R& o) : v(o.v) { std::puts("copy"); } R(R&& o) : v(o.v) {} ~R() { v = -9; } explicit operator bool() const { return v != 0; } };
int n;
R make(int v) { ++n; return R(v); }
int main() { R r = make(3) ?: make(4); R q = make(0) ?: make(5); std::printf("%d %d %d\n", r.v, q.v, n); }
