#include <cstdio>
struct A { void f(int); void f(long); };
struct B { static void f(int); static void f(long); };
struct C { static void f(int); };
void g(int); void g(long); void h(int);
template <class T> auto t(int) -> decltype(T::f, 1) { return 1; }
template <class T> char u(decltype(T::f)*) ; 
template <class T> int u(...);
int main() { printf("%d %d\n", (int)sizeof(u<B>(0)), (int)sizeof(u<C>(0))); }
