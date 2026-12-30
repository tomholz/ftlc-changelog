// The same inside a class template.
#include <cstdio>
template <class U> struct S {
    template <class T> int f(T) { return 1; }
    template <> int f<int>(int) { return 2; }
};
int main() { S<char> s; std::printf("%d %d\n", s.f(1.0), s.f(1)); }
