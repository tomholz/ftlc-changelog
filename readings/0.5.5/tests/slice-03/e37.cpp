#include <cstdio>
class O {
    struct P { int n; };
public:
    struct I { static P p; static P make(); };
    static int get() { return I::p.n + I::make().n; }
};
O::P O::I::p = {3};
O::P O::I::make() { return {4}; }
int main() { std::printf("%d\n", O::get()); }
