#include <functional>
#include <cstdio>
#include "t.h"
int other();
int main() { std::printf("%d %d\n", B().go(), other()); }
