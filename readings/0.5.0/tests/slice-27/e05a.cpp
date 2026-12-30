// Explicit specializations of member function templates written inside the class.
#include <cstdio>
struct S {
    template <class T> int f(T) { return 1; }
    template <> int f<int>(int) { return 2; }
    template <> int f(char) { return 3; }
    template <int N> static int g() { return N; }
    template <> int g<7>() { return 70; }
};
int main() { S s; std::printf("%d %d %d %d %d\n", s.f(1.0), s.f(1), s.f('a'), S::g<1>(), S::g<7>()); }
