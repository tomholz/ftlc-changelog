#include "t.h"
#include <cstdio>
extern template int zero<int>;
int other();
int main() { std::printf("%d %d\n", zero<int>, other()); }
