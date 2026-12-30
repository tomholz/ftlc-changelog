#include <cstdio>
template <class T> struct A {
    T x;
    T A::*p = &A::x;
    int (A::*m)(int) = &A::add;
    int add(int k) { return x + k; }
    struct N { T A::*q; int (A::*r)(int); };
    static int run(A& a, int (A::*f)(int), T A::*d) { return (a.*f)(1) + a.*d; }
};
template <class T> struct A<T*> { T* x; T* A::*p = &A::x; int (A::*m)() = &A::get; int get() { return *x; } };
int main() { A<int> a{4}; A<int>::N n{&A<int>::x, &A<int>::add}; int v = 6; A<int*> b{&v}; std::printf("%d %d %d\n", A<int>::run(a, a.m, a.p), (a.*n.r)(2), (b.*(b.m))() + *(b.*(b.p))); }
