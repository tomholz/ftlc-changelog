#include <cstdio>
#include "c.h"
int other();
int main() { bump(); bump(); int o = other(); std::printf("%d %d\n", bump(), o); }
