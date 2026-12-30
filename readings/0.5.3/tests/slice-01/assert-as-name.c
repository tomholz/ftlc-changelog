#define NDEBUG
#include <assert.h>
#include <stdio.h>
#define NAME assert
struct ops { int assert; };
int main(void) { struct ops o = {3}; o.NAME = 4; printf("%d\n", o.assert); }
