#include <stdio.h>
struct tm { int mine; };
int b(void);
int main(void) { struct tm t = {3}; printf("%d %d\n", t.mine, b()); return 0; }
