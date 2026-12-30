// A class template of a header that two files read with different macros, with another file's own template between.
#include <cstdio>
#define EXTRA 1
#include "t.h"
int b(); int c(Box<int>);
int main() { std::printf("%d %d %d\n", b(), c(Box<int>{3}), extra()); }
