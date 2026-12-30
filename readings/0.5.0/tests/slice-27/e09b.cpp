// The same for a member function template.
#include <cstdio>
struct S { template <class T> int f(T&&) { return 1; } };
template <> int S::f(int&) { return 2; }
template <> int S::f(int&&) { return 4; }
int main() { S s; int i = 0; std::printf("%d %d %d\n", s.f(i), s.f(1), s.f(1.0)); }
