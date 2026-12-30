#include <string.h>
#include <stdio.h>
#define STR(x) #x
#define XSTR(x) STR(x)
int other(void) {
    puts(XSTR(strerror_r));
    return 0;
}
