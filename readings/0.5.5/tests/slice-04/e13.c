#include <stdio.h>
static int and = 3;
static int get(void) { return and; }
#include <iso646.h>
int main(void) { printf("%d %d\n", get(), 1 and 0); }
