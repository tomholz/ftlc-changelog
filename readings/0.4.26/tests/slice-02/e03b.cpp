#include <cstdio>
#include <initializer_list>
struct P { int x; P(int a, int b) : x(a + b) {} };
struct Q { int a, b, c; };
struct H {
    int k;
    H(std::initializer_list<P>) : k(1) {}
    H(Q, Q) : k(2) {}
};
int main() { H h{{1, 2, 3}, {4, 5, 6}}; printf("%d\n", h.k); }
