#include <cstdio>
#include <type_traits>
struct A { static int n; };
int A::n = 5;
int main() { A a; int A::*q = nullptr; (void)q; int* p = &a.n; static_assert(std::is_same_v<decltype((a.n)), int&>); std::printf("%d\n", *p); }
