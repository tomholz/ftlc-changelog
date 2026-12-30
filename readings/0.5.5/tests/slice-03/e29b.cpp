#include <cstdio>
struct B { int b = 1; };
class A {
    using T = short;
    enum { K = 7 };
    static int hid() { return 5; }
public:
    struct : B { T x = 2; int sum() { return b + x + K + hid(); } } m;
};
int main() { A a; std::printf("%d %d\n", a.m.sum(), (int)sizeof a.m.x); }
