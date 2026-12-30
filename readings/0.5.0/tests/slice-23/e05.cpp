// Inheriting constructors through an alias template whose target is not the base's own name.
#include <cstdio>
template <class T> struct Base { int v; Base(int a, int b) : v(a + b) {} };
template <class T> struct Pick { using type = Base<T>; };
template <class T> using Alias = typename Pick<T>::type;
struct D : Alias<int> { using Alias<int>::Alias; };
int main() { D d(1, 2); std::printf("%d\n", d.v); }
