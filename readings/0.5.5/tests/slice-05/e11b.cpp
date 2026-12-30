#include <cstdio>
#include <initializer_list>
struct Other { };
using Al = Other;
namespace n {
    template <class T> struct Real { T v; explicit Real(T v, T w = 1) : v(v + w) {} Real(std::initializer_list<T> l) : v(T(l.size())) {} };
    using Al = Real<long>;
}
template <class T> using AT = n::Real<T>;
template <class T> struct D : AT<T> { using AT<T>::Real; D() = delete; };
struct G : n::Al { using n::Al::Real; G() = delete; };
struct M : AT<int> { using AT<int>::Real; };
int main() { D<int> a(1), a2{1, 2, 3}; G c(3), c2{4, 5}; M m(5); printf("%d %d %ld %ld %d\n", a.v, a2.v, c.v, c2.v, m.v); }
