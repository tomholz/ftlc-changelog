#include <stdio.h>
#define STR(x) #x
#define A 1
#define OPEN STR(A
int main(void) { puts(OPEN )); }
