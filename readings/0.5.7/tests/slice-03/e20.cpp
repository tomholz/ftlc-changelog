#include <cstdio>
struct S { int a, b; int f() const { return a; } int g() const { return b; } };
struct Str { const char* p; int n; constexpr Str(const char* s) : p(s), n(0) { while (s[n]) ++n; } constexpr ~Str() {} };
constexpr int len(const Str& s) { return s.n; }
struct H { int n; const char* q; constexpr H(const Str& s) : n(s.n), q(s.p) {} };
int pick(int k) {
    static int (S::*const tab)() const = &S::g;
    static constexpr int S::*mp = &S::b;
    static constexpr H h{Str("hello")};
    S s{3, 4};
    return (s.*tab)() + s.*mp + h.n * k;
}
int main() { std::printf("%d\n", pick(10)); }
