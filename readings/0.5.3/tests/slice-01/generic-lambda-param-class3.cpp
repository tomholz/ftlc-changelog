#include <cstdio>
template <class T> struct W { T t = 2; int call(auto y) const { return t + y; } int two(auto a, auto b) const { return a + b; } };
int main() {
    auto f = [](auto x, const char (&buf)[sizeof(W<int>)], auto z) { W<int> w; return w.call(x) + w.two(x, z) + buf[0]; };
    char b[4] = {};
    std::printf("%d\n", f(1, b, 4));
}
