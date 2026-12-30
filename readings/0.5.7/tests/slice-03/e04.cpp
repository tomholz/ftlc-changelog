#include <cstdio>
struct S { unsigned a : 3; };
unsigned id(unsigned v) { return v; }
int main() {
    S s{0};
    std::printf("%d", (unsigned)(s.a = 0) - 1 < 0);
    std::printf(" %d", (unsigned)(++s.a) - 5 < 0);
    std::printf(" %d", (unsigned)(s.a++) - 5 < 0);
    std::printf(" %d", static_cast<unsigned>(--s.a) - 5 < 0);
    std::printf(" %d\n", (unsigned)(s.a -= 1) - 5 < 0);
}
