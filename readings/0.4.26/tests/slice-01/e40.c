#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
int main(void) { printf("%ld\n", (long)RTLD_NEXT); }
