#include <cstdio>
#include "h.h"
#include "extra.h"
Box(const char*) -> Box<int>;
int b();
int main() { Box x(1, 2); Box y("q"); printf("%zu %zu %d\n", sizeof x, sizeof y, b()); }
