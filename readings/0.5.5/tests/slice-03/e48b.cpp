#include <cstdio>
template <class T> struct A {
    T x;
    struct N { T (A::*p); T get(A& a) { return a.*p; } };
    static T A::*first();
};
template <class T> T A<T>::*A<T>::first() { T (A::*r) = &A::x; return r; }
template <class T> struct A<T*> { T* x; T* (A::*p) = &A::x; };
int main() { A<int> a{4}; A<int>::N n{&A<int>::x}; int v = 6; A<int*> b{&v}; std::printf("%d %d %d\n", n.get(a), a.*A<int>::first(), *(b.*(b.p))); }
