#include <cstdio>
int log_ = 0;
struct P { int v; P(int a) : v(a) {} P& get() { log_ += v; return *this; } };
int operator+(int a, P p) { log_ += 100 * (a + p.v); return 0; }
int main() { int a[3] = {4, 5, 6}; P p(1); int(a[1]) + p; decltype(p)(a[2]).get(); printf("%d\n", log_); }
