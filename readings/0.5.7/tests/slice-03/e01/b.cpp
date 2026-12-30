#include "h.h"
#include <cstdio>
int bump_b() { return ++counter; }
int main() { bump_a(); bump_a(); int r = bump_b(); std::printf("%d %d\n", r, counter); }
