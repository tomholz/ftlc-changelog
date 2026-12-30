#define _GNU_SOURCE
#include <string.h>
#include <stdio.h>
int other(void);
int main(void) {
    char b[64];
    puts(strerror_r(2, b, sizeof b));
    return other();
}
