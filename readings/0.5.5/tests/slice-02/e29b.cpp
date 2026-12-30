#include <cstdio>
void f(int) = delete("use the double form");
void f(double) { puts("ok"); }
struct S { int v = 3; S() {} S(const S&) = delete("not copyable"); };
int main() { f(1.0); S s; printf("%d\n", s.v); }
