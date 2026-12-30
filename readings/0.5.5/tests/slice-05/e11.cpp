#include <cstdio>
template <class T> struct Base { T v; Base(T v) : v(v) {} };
namespace n { template <class T> struct Real { T v; Real(T v) : v(v) {} int pad() { return 0; } }; template <class T> using AT = Real<T>; using Al = Real<long>; struct Pl { int v; Pl(int v) : v(v) {} }; using PA = Pl; }
template <class T> using AT = n::Real<T>;
template <class T> struct D : AT<T> { using AT<T>::Real; private: int own = 0; };
template <class T> struct D2 : n::AT<T> { using n::AT<T>::Real; private: int own = 0; };
struct G : n::Al { using n::Al::Real; private: int own = 0; };
struct H : n::PA { using n::PA::Pl; private: int own = 0; };
struct K : n::Pl { using n::PA::PA; private: int own = 0; };
struct L : n::AT<int> { using n::AT<int>::Real; private: int own = 0; };
int main() { D<int> a(1); D2<int> b(2); G c(3); H d(4); K e(5); L f(6); printf("%d %d %ld %d %d %d\n", a.v, b.v, c.v, d.v, e.v, f.v); }
