#include <cstdio>
int pick(long) { return 1; }
int before() { return pick(1.5); }
#include "h.h"
int after() { return pick(1.5); }
int a();
int main() { printf("%d %d %d\n", a(), before(), after()); }
