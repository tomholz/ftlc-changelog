// A header with templates that two files read with different macros.
#include <cstdio>
#define EXTRA 1
#include "t.h"
int b();
int main() { std::printf("%d %d %d\n", twice(1), S<int>{1}.get(), b()); }
