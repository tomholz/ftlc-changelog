// Branches on __builtin_constant_p of a parameter that inlining makes constant.
#include <cstdio>
static inline int kind(int n) {
    if (__builtin_constant_p(n)) return 1;
    return 2;
}
static inline int both(int n) {
    if (__builtin_constant_p(n) && n > 2) return 1;
    return 2;
}
static inline int arm(int n) { return __builtin_constant_p(n) ? 1 : 2; }
static inline int negated(int n) {
    if (!__builtin_constant_p(n)) return 2;
    return 1;
}
int main() { std::printf("%d %d %d %d\n", kind(3), both(3), arm(3), negated(3)); }
