#include <stdio.h>
struct S { int x, y; };
static __attribute__((noinline)) int f(const struct S* a, int* b) { *b = 9; return a->x * 10 + a->y; }
int main(void) {
    struct S s; s.x = 1; s.y = 2;
    printf("%d\n", f(&s, &s.y));
}
