#include <cstdio>
void f(int) {}
long g(long) { return 0; }
struct S { void m() {} };
template <auto F> struct Kind { static constexpr const char* name = "other"; };
template <void (*F)(int)> struct Kind<F> { static constexpr const char* name = "void(int)"; };
template <long (*F)(long)> struct Kind<F> { static constexpr const char* name = "long(long)"; };
template <void (S::*F)()> struct Kind<F> { static constexpr const char* name = "member"; };
int main() { std::printf("%s %s %s\n", Kind<&f>::name, Kind<&g>::name, Kind<&S::m>::name); }
