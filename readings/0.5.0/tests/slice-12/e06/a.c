#include <stdio.h>
#include <limits.h>
volatile int m = INT_MAX;
int main(void) { int r = m + 1; printf("%s\n", r == INT_MIN ? "wrapped" : "other"); return 0; }
