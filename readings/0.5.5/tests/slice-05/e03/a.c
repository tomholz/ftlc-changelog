#define _GNU_SOURCE
#include <string.h>
#include <stdio.h>
int main(void) {
    char buf[64];
    const char *p = strerror_r(2, buf, sizeof buf);
    puts(p);
    return 0;
}
