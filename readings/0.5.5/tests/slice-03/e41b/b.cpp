#include "h.h"
#include <cstdio>
Mem::~Mem() { std::puts("~Mem"); }
int main() { Base* b = make(); std::printf("%d\n", b->f()); delete b; }
