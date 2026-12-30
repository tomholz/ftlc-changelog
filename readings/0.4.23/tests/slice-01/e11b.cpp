#include <cstdio>
#include <type_traits>
int g = 7;
template <class T> struct Wrap { T w; };
template <class T, int* P> struct Ptr { T t; Ptr(T x) : t(x) {} int get() { return *P; } };
template <class T> using GPtr = Ptr<T, &g>;
template <class T, template <class> class C> struct Tt { C<T> c; Tt(T x) : c{x} {} };
template <class T> using WrapTt = Tt<T, Wrap>;
int main() {
  GPtr p(1);
  WrapTt q(2.5);
  std::printf("%d %g %d\n", p.get(), q.c.w, (int)std::is_same_v<decltype(q), Tt<double, Wrap>>);
}
