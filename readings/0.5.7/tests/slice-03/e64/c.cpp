#include "h.h"
#include <cstdio>
int helper(int);
extern "C" { static int cfun(int v) { return v; } }
int other();
int main() { std::printf("%d %d %d %d\n", twice(1), helper(2), cfun(3), other()); }
