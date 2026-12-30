// A member template defined outside its class with its qualified name in parentheses.
#include <cstdio>
namespace N { struct S { template <class T> int f(T); template <class T> T g(T); }; }
template <class T> int (N::S::f)(T t) { return int(sizeof t); }
template <class T> T (N::S::g)(T t) { return t + 1; }
int main() { N::S s; std::printf("%d %d %d\n", s.f(1), s.f('a'), s.g(4)); }
