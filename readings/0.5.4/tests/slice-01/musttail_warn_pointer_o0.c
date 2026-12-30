#include <stdio.h>
static int one(int x) { return x + 1; }
static int two(int x) { return x + 2; }
int call(int (*fn)(int), int x) { __attribute__((musttail)) return fn(x); }
int main(int argc, char** argv) { (void)argv; printf("%d\n", call(argc > 1 ? one : two, 3)); }
