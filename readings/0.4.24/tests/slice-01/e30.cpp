#include <cstdio>
struct S { char c; } s __attribute__((aligned(64)));
struct O { char x; struct I { char c; } in __attribute__((aligned(16))); char y; };
int main() {
    struct Q { char c; } l __attribute__((aligned(32)));
    l.c = 0;
    std::printf("%d %d %d %d\n", int(sizeof(S)), int(alignof(S)), int(alignof(O::I)), int(alignof(Q)));
    std::printf("%d %d %d\n", int((unsigned long)&s % 64), int((unsigned long)&l % 32), int(sizeof(O)));
}
