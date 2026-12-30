#include <cstdio>
namespace N { template <class... T> int g(T... t) { return sizeof...(T) + (0 + ... + t); } }
struct M { template <class... T> int h() { return sizeof...(T); } };
template <class... T> int f(T... t) { M m; int a = (N::g<T&...>(t...)); int b = (m.template h<T*...>()); int c = (m.template h<T&&..., int>() + 1); return a * 100 + b * 10 + c; }
int main() { printf("%d\n", f(1, 2)); }
