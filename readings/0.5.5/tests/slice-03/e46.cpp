#include <cstdio>
template <class F = decltype([](auto a) { return a + 1; })> int f(auto x, F g = {}) { return g(x); }
int h(auto x, int y = [](auto z) { return z * 2; }(4)) { return x + y; }
int main() { std::printf("%d %d\n", f(1), h('a') - 'a'); }
