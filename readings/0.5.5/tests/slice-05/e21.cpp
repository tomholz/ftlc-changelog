#include <cstdio>
#include <type_traits>
struct A { template <class T> A(T) {} };
struct B { template <class T = int> B() {} };
struct C { template <class... T> C(T...) {} };
int main() {
    printf("%d %d %d\n", std::is_default_constructible_v<A>, std::is_default_constructible_v<B>, std::is_default_constructible_v<C>);
    B b; C c;
#ifdef BAD
    A a;
#endif
}
