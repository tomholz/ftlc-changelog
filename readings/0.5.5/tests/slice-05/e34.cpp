#include <cstdio>
template <class T> struct S { int f() { return 1; } int g(); static int h() { return 1; } S() {} int k(); };
template <class T> int S<T>::g() { return 1; }
template <> int S<int>::f();
template <> int S<int>::g();
template <> int S<int>::h();
int use() { S<int> s; return s.f() * 100 + s.g() * 10 + S<int>::h(); }
template <> int S<int>::f() { return 2; }
template <> int S<int>::g() { return 3; }
template <> int S<int>::h() { return 4; }
template <> int S<int>::f();
int main() { printf("%d %d\n", use(), S<char>().f()); }
