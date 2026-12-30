#include <stdio.h>
struct S { long* p; };
int main(void) { long n = 0; struct S s = {&n}; printf("%ld\n", s.p); }
