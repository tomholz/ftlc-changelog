// Overloaded function templates declared with aliases of classes and defined with the classes' own names.
#include <cstdio>
struct Real { int v; }; struct Other { int v; };
using A1 = Real; using A2 = Other;
template <class T> int f(T t, const A1& a);
template <class T> int f(T t, const A2& a);
int use() { return f(1, Real{1}) * 100 + f(1, Other{1}); }
template <class T> int f(T t, const Other& a) { return a.v + (int)t + 20; }
template <class T> int f(T t, const Real& a) { return a.v + (int)t + 10; }
int main() { std::printf("%d\n", use()); }
