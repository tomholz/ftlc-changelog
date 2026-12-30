#include <cstdio>
template <class T> struct Fr { friend int hello(Fr) { return 7; } friend int later(Fr); };
template <class T> constexpr int sz() { return sizeof(Fr<T>) + 1; }
namespace N { int f(char (*)[sz<int>()]); struct C { static int g(Fr<char>); }; }
int N::f(char (*)[sz<int>()]) { return 1; }
int N::C::g(Fr<char>) { return 2; }
int later(Fr<int>) { return 9; }
int main() { char a[2]; std::printf("%d %d %d %d\n", N::f(&a), N::C::g({}), hello(Fr<int>()), later(Fr<int>())); }
