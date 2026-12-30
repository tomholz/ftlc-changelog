// A static function in a header, and a file that does not include it declares and defines its own.
#include <cstdio>
#include "t.h"
int b(); int c();
int main() { std::printf("%d %d %d\n", f(0), b(), c()); }
