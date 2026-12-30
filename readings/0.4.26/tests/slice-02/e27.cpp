#include <cstdio>
struct Str { char c[4]; constexpr Str(const char (&s)[4]) : c{s[0], s[1], s[2], 0} {} };
struct S {
    template <class T> int f() { return 1; }
    template <Str s> int f() { return s.c[0]; }
};
template <class T> int g() { return 1; }
template <Str s> int g() { return s.c[1]; }
int main() { printf("%d %d\n", S().f<"abc">(), g<"abc">()); }
