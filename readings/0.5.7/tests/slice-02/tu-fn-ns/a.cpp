#include <cstdio>
#include "lib.h"
int lib::pick(int) { return 1; }
int b();
int main() { printf("%d %d\n", lib::pick(0), b()); }
