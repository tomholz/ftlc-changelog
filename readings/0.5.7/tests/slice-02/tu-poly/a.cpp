#include <cstdio>
#include "h.h"
Base* make();
int main() { Base* b = make(); printf("%d\n", b->go()); delete b; }
