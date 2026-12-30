#include <stdio.h>
static int co_await(int x) { return x + 1; }
static int co_yield(int x) { return x * 2; }
int main(void) { int co_return = 4; co_return = co_await(co_return); printf("%d %d\n", co_return, co_yield(3)); return 0; }
