#include <dlfcn.h>
#include <stdio.h>
int main(void) { puts(dlopen("libm.so.6", RTLD_NOW) ? "opened" : "not opened"); }
