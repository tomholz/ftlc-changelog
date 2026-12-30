#include <cstdio>
template <class T> struct A { struct N; N* p = nullptr; static const int s = 1; int get(); N& ref() { return *p; } };
template <class T> struct A<T>::N { struct M { T w; }; T v; M m; };
template <class T> int A<T>::get() { return p->v; }
template <class T> struct Outer { struct N; struct U { typename Outer::N* q; int r() { return q->v; } static constexpr int z = sizeof(typename Outer::N); }; U u; };
template <class T> struct Outer<T>::N { T v; };
int main() { A<int>::N n{5, {6}}; A<int> a; a.p = &n; Outer<int>::N on{8}; Outer<int> o{{&on}}; printf("%d %d %d %d\n", a.get(), a.ref().m.w, o.u.r(), Outer<int>::U::z); }
