// Argument-dependent lookup in one file does not find a function that only another file declares.
#include <cstdio>
#include "t.h"
int pick(Any) { return 1; }
int other();
int main() { std::printf("%d %d\n", pick(1), other()); }
