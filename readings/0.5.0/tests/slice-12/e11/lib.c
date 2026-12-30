#include <stdio.h>
int shared_value = 5;
__attribute__((constructor)) static void hello(void) { puts("member linked"); }
