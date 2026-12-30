#include <cstdio>
struct S {
    int n = 3;
    template <class Self, class T> operator T*(this Self&& self) { return nullptr; }
    template <class T> operator T(this const S& self) { return T(self.n); }
};
struct M { template <class Self> operator int(this Self&&) { return __is_same(Self, M&) ? 1 : __is_same(Self, const M&) ? 2 : 3; } };
int main() {
    S s; int a = s; long b = s; double d = s; M m; const M c;
    int x = m, y = c, z = M{};
    std::printf("%d %ld %g %d %d %d\n", a, b, d, x, y, z);
}
