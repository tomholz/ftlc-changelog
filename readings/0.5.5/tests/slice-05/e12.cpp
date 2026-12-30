#include <cstdio>
template <class T> struct B { T b = 5; int get() { return b; } };
template <class T> struct O {
    int base = 1;
    struct : B<T> { int c = 6; int f() { return this->b + c; } } x;
    class : public B<T> { public: static int s() { return 9; } } y;
    static constexpr int k = 3;
};
struct P {
    int k() { return x.f(); }
    struct : B<int>, B<long> { int f() { return B<int>::b + hidden(); } } x;
private:
    static int hidden() { return 40; }
};
int main() { O<int> o; P p; printf("%d %d %d %d\n", o.x.f(), o.y.get(), o.y.s(), p.k()); }
