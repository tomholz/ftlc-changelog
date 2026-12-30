// Overloaded function templates that differ in the pointer type of a value parameter.
#include <cstdio>
struct A { int x; long y; };
template <int A::*P> int f() { return 1; }
template <long A::*P> int f() { return 2; }
int one(int) { return 0; }
int two(long) { return 0; }
template <int (*F)(int)> int g() { return 3; }
template <int (*F)(long)> int g() { return 4; }
int main() { std::printf("%d %d %d %d\n", f<&A::x>(), f<&A::y>(), g<one>(), g<two>()); }
