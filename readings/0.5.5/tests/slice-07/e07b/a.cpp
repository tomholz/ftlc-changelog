#include <cstdio>
struct A { template <class T> int f(); template <class T> static int g(); };
template <> int A::f<int>();
template <> int A::g<int>();
int main() { A a; std::printf("%d %d\n", a.f<int>(), A::g<int>()); }
