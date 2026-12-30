#include <stdio.h>
struct S { int a; int b; };
enum { B = (int)(unsigned long)&((struct S*)0)->b };
_Static_assert((unsigned long)(char*)8 == 8, "");
static int arr[(unsigned long)&((struct S*)0)->b];
int main(void) { printf("%d %d\n", B, (int)sizeof arr); }
