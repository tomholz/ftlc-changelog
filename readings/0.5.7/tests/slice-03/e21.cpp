#include <cstdio>
int one() { return 1; }
int two() { return 2; }
struct F {
    int (*p)();
    template <class T> F(T q) : p(q) {}
    friend bool operator==(const F&, const F&) = default;
};
int main() { F f(one); std::printf("%d %d %d\n", f == one, f == two, two != f); }
