#include "a.h"
static void f() { std::puts("b"); }
void other() { call<f>(); }
