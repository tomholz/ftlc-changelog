#include <cstdio>
template <class T> T id(T t) { return t; }
int main() {
    double x = 1.5; int n = 2;
    auto f = [n](auto y) -> decltype(id(x)) { decltype(x * y) z = y + 0.5; decltype(id(x + n)) w = n; return z + w; };
    auto g = [&n](int y) { auto h = [y](int k) { decltype(x + k) q = y / 2.0; return q; }; return h(1) + n; };
    std::printf("%g %g\n", f(2), g(3));
}
