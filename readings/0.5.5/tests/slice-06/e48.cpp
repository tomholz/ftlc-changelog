// A deduction guide whose type names its own parameters in decltype.
#include <cstdio>
template <class T> struct B { T t; template <class U> B(U u) : t(u()) {} };
template <class F> B(F f) -> B<decltype(f())>;
int main() { B b([] { return 2.5; }); std::printf("%.1f %d\n", b.t, (int)sizeof(b)); }
