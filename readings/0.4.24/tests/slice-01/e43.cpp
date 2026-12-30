#include <cstdio>
struct S {
    using T = char;
    enum { U = 9 };
    template <class T> int f(T x) { T y = x; return int(sizeof(T)) + int(y); }
    template <int U> int g() { return U; }
};
template <class A> struct Q { using T = char; template <class T> int f(T x) { T y = x; return int(sizeof y); } };
int main() { S s; std::printf("%d %d %d\n", s.f(1.0), s.g<4>(), Q<int>().f(1.0)); }
