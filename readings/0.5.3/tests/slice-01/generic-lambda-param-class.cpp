#include <cstdio>
template <class T> struct W { T t = 2; int call(auto y) const { return t + y; } int two(auto a, auto b) { return a + b; } };
template <class T> struct Z { static int st(auto y) { return y; } auto lam() { return [](auto q) { return q; }; } };
int main() {
    auto f = [](auto x, const W<int>& w, decltype(Z<long>::st(1)) z) { return w.call(x) + z; };
    std::printf("%d\n", f(1, {}, 4));
}
