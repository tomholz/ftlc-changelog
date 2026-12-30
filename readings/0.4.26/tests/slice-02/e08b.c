#include <stdio.h>
typedef struct { long a, b; } T4;
_Atomic T4 g;
T4 h;
void st(T4 v) { g = v; }
T4 ld(void) { return g; }
int main(void) { T4 v = {1, 2}; st(v); h = ld(); printf("%ld %ld\n", h.a, h.b); }
