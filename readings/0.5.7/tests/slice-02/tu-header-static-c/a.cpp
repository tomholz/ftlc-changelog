#include "h.h"
extern "C" int c(void);
extern "C" int printf(const char*, ...);
int main() { ++level; printf("%d %d\n", level, c()); }
