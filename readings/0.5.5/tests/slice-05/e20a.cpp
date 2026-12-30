#include <cstdio>
#include <initializer_list>
#include <vector>
struct B {
    int k;
    template <class T> B(std::initializer_list<T> l) : k(int(l.size()) * 10 + int(sizeof(T))) {}
    B(int, int) : k(1) {}
};
struct D : B { using B::B; };
struct E { int k; E(std::initializer_list<double>) : k(8) {} E(std::initializer_list<int>) : k(4) {} E(int, int) : k(0) {} };
struct F : E { using E::E; };
int main() { D d{1, 2}; D d2 = {1.0, 2.0, 3.0}; F f{1, 2}; F g{1.5, 2.5}; printf("%d %d %d %d\n", d.k, d2.k, f.k, g.k); }
