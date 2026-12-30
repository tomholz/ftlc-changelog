#include <cstdio>
struct N { N() {} };
template <unsigned long> struct Z {};
template <class T, class = Z<sizeof(*new T(1))>> int f(int) { return 1; }
template <class T> int f(...) { return 2; }
template <class T, bool = noexcept(new T(1))> int g(int) { return 1; }
template <class T> int g(...) { return 2; }
template <class T> int h(Z<sizeof(new T(1))>*) { return 1; }
template <class T> int h(...) { return 2; }
int main() { printf("%d %d %d %d\n", f<int>(0), f<N>(0), g<N>(0), h<N>(nullptr)); }
