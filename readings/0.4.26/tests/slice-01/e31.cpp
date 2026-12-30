#include <cstdio>
#include <utility>
template <class T, class... A> concept Newable = requires(A&&... a) { new T(std::forward<A>(a)...); };
template <class T> struct Holder {
    using P = decltype(new T(1, 2));
    P p = new T(3, 4);
    template <class U = decltype(new typename T::Sub(T(1, 1)))> static int sub() { return sizeof(U); }
};
struct Pt { struct Sub { explicit Sub(Pt) {} }; int s; Pt(int a, int b) : s(a + b) {} };
int main() { Holder<Pt> h; std::printf("%d %d %d %d\n", h.p->s, Holder<Pt>::sub<>() > 0, Newable<Pt, int, int>, Newable<Pt, int>); }
