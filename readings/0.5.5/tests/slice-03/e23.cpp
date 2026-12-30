#include <cstdio>
#include <utility>
#define P1 + 1 - 1 + 1 - 1 + 1 - 1 + 1 - 1
#define P2 P1 P1 P1 P1 P1 P1 P1 P1
#define P3 P2 P2 P2 P2 P2 P2 P2 P2
template <int G, int I> struct B { int v; B(int n) : v(n) {} };
template <int G, class S> struct D;
template <int G, int... I> struct D<G, std::integer_sequence<int, I...>> : B<G, I>... {
    D() : B<G, I>(I P3)... {}
    int sum() { return (0 + ... + B<G, I>::v); }
};
template <int... G> int all(std::integer_sequence<int, G...>) { return (0 + ... + D<G, std::make_integer_sequence<int, 64>>().sum()); }
int main() { std::printf("%d\n", all(std::make_integer_sequence<int, 20>())); }
