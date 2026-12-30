#include <cstdio>
class A {
    int v = 5;
    int friend get(const A& a) { return a.v; }
    void constexpr friend set(A& a, int x) { a.v = x; }
};
int main() { A a; set(a, 9); std::printf("%d\n", get(a)); }
