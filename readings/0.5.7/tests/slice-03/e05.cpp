#include <cstdio>
struct S { unsigned a : 3; };
int main() {
    S s{0};
    std::printf("%d\n", s.a++ - 1 < 0);
}
