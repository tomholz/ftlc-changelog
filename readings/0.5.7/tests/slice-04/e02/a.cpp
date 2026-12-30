// A static function template in a header: each file has its own function and local variable.
#include "h.hpp"
#include <cstdio>
int other();
int main() { next(1); next(1); int o = other(); std::printf("%d %d\n", o, next(1)); }
