#include <string.h>
#include <stdio.h>
int other(void) {
    char b[64];
    int r = strerror_r(2, b, sizeof b);
    printf("%d %s\n", r, b);
    return 0;
}
