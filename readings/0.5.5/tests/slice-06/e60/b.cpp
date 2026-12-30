#include "u.h"
static int f(int);
static int g(int (*p)(int)) { return p(0) + f(0); }
static int f(int) { return 2; }
int b() { return g(f) * 10 + call(0); }
static int f(int);
int b2() { return f(1); }
