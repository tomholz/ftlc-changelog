#include <stdio.h>
/* iso646.h is included further down: until then these are ordinary names. */
static int or = 1;
static int get(void) { return or; }
#include <iso646.h>
int main(void) { printf("%d %d\n", get(), 0 or 2); return 0; }
