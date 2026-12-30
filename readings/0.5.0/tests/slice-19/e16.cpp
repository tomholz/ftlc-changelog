#include <cstdio>
int a = 1, b = 2;
auto& pick(bool c) { return c ? a : b; }
auto&& pick2(bool c) { return c ? a : b; }
struct S { int v; };
S s1{1}, s2{2};
auto& pick3(bool c) { return c ? s1.v : s2.v; }
const int k = 9;
auto&& pick4(bool c) { return (c ? a : b) = 6; }
int main(int argc, char**) {
    pick(argc > 0) = 5;
    pick2(argc > 1) = 7;
    pick3(argc > 0) = 8;
    pick4(argc > 5);
    std::printf("%d %d %d %d\n", a, b, s1.v, s2.v);
}
