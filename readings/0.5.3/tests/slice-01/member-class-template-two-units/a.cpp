#include "t.h"
#include <cstdio>
int other();
int main() { std::printf("%d %d\n", O::In<int>().f(), other()); }
