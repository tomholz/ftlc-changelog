// One of two overloaded static member functions, already chosen, is passed to a function template.
#include <cstdio>
struct S { static int f(int) { return 1; } static int f(long) { return 2; } };
template <class R, class A> int g(R (*p)(A)) { return p(A()) * 10 + int(sizeof(A)); }
template <class R, class A> int h(R (&p)(A)) { return p(A()) * 10 + int(sizeof(A)); }
template <int (*F)(long)> int viaptr() { return g(F); }
template <int (&F)(long)> int viaref() { return h(F); }
int main() { std::printf("%d %d\n", viaptr<S::f>(), viaref<S::f>()); }
