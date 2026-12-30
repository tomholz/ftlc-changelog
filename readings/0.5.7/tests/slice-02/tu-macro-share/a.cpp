#include <cstdio>
#include "in.h"
#undef M
#define M 1
#include "outer.h"
int b(); int c();
int main() { printf("%d %d %d\n", value(), b(), c()); }
