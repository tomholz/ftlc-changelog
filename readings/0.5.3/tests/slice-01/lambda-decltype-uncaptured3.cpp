#include <cstdio>
#include <vector>
struct P { int a; double b; };
int main() {
    P p{1, 2.5}; auto [q, r] = p; std::vector<int> v{1}; int& ref = p.a; int n = 1;
    auto f = [&n](int y) { decltype((r)) z = *new double(y); decltype(v[0] + r) w = 0.5; decltype(v.size()) s = 1; decltype(ref) t = n; return z + w + s + t; };
    auto g = [n]<class T>(T y) { return [y](decltype(v)::value_type k, decltype(r) m) { return decltype(q + r)(k) + m; }(y, 0.25) + n; };
    std::printf("%g %g\n", f(2), g(3));
}
