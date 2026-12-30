#include <string.h>
#include <stdio.h>
int get(char *buf, size_t n) { int r = strerror_r(2, buf, n); return r; }
