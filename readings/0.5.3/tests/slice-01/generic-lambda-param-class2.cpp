#include <cstdio>
template <class T> struct W { T t = 2; int call(auto y) const { return t + y; } int two(auto a, auto b) const { return a + b; } };
int main() {
    auto f = [](auto x, const W<int>& w, auto z) { return w.call(x) + w.two(x, z); };
    std::printf("%d\n", f(1, {}, 4));
}
