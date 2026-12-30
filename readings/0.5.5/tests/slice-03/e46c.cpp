#include <cstdio>
template <class F> int call(F f) { return f(2.0); }
int f(auto x) {
    int (*p)(double) = [](auto c) { return (int)sizeof c; };
    auto g = [](auto y) { auto h = [](auto z) { return (int)sizeof z; }; return h(1.0) * 10 + (int)sizeof y; };
    return p(1.0) * 1000 + g(x) + call([](auto q) { return (int)sizeof q; }) * 10000;
}
int main() { std::printf("%d\n", f('a')); }
