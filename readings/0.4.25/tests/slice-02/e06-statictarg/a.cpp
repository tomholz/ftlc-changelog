#include "a.h"
static void f() { std::puts("a"); }
int main() { call<f>(); other(); }
