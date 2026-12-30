#include "h.h"
static int add(Pt* p, int k) { return p->a + p->b + k; }
struct Ops ops = {add};
int run(Fn f) { Pt p = {5, 6}; return f(&p, 1); }
