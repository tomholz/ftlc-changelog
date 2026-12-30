#include <cstdio>
void f(int) {}
void f(double) = delete("use the int overload");
template <class T> void g(T) = delete("no g");
struct S { S() = default; S(const S&) = delete("not copyable"); };
int main() { f(1); S s; (void)s; std::puts("ok"); }
