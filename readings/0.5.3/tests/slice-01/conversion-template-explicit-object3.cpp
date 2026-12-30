#include <cstdio>
namespace ns { template <class A, class B> struct Pair { A a; B b; }; }
struct S {
    int v = 3;
    template <class T, class U> operator ns::Pair<T, U>(this const S& self) { return {T(self.v), U(self.v + 1)}; }
};
int main() { S s; ns::Pair<int, long> p = s; std::printf("%d %ld\n", p.a, p.b); }
