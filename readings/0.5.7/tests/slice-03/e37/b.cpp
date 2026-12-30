#include "h.h"
#include <cstdio>
static int mul(Pt* p, int k) { return p->a * p->b + k; }
int main() { Pt p = {1, 2}; std::printf("%d %d\n", ops.f(&p, 4), run(mul)); }
