#include <float.h>
#include <stdio.h>
int other(void) {
#ifdef FLT32_DIG
    puts("defined");
#else
    puts("not defined");
#endif
    return 0;
}
