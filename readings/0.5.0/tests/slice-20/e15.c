#include <stdio.h>
static inline int kind(int x) { if (__builtin_constant_p(x)) return 1; return 2; }
int main(void) { printf("%d\n", kind(3)); }
