// The type of a member template's value parameter names a private member; the argument is a public constant.
#include <cstdio>
class S {
    enum E { a, b };
    struct P { typedef int T; };
    static int h(int);
public:
    static constexpr E pub = b;
    template <E e> int f() { return e; }
    template <E e> static int g(int) { return e + 1; }
    template <E e> static int g(const char*) { return e + 2; }
    template <P::T v> int k() { return v; }
    template <decltype(h(0)) v> int m() { return v; }
};
int main() { S s; std::printf("%d %d %d %d %d\n", s.f<S::pub>(), S::g<S::pub>(0), S::g<S::pub>(""), s.k<5>(), s.m<6>()); }
