#include <cstdio>
int run(auto x) { auto l = [](auto a, int (*p)(decltype(a)), auto b) { return p(a) * 10 + sizeof(b); }; return l(1, [](int q) { return q + 1; }, x); }
auto sum(auto first, auto... rest) { auto l = [](auto... v) { return (0 + ... + v); }; return first * 100 + l(rest...); }
struct S { auto m(auto x) { return [](auto a, auto b) { return a - b; }(x, 1.5); } };
int main() { printf("%d %d %.1f\n", run(2.5), (int)sum(2, 3, 4.0), S().m(3)); }
