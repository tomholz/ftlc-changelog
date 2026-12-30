#include <cstdio>
struct S { template <class T> static void f(T x) { std::printf("f %d\n", int(x)); } template <class T> struct N { static void g() { std::puts("g"); } }; };
int main() {
    S s;
    decltype(s)::f<int>(3);
    decltype(s)::N<int>::g();
}
