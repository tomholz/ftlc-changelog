#include <stdio.h>
static int slow(int a) { int s = 0; for (int i = 0; i < a; i++) s += i * a ^ s; return s; }
/* The expectation is written on the value, the condition compares the call with 0. */
__attribute__((noinline)) int f(int a) {
    if (__builtin_expect(a, 1) == 0) return slow(a + 5);
    return a + 1;
}
int main(void) { printf("%d %d\n", f(0), f(3)); }
