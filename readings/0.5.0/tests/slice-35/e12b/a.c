#include <stdio.h>
int one(int x) { return x > 3 ? x * 2 : x - 1; }
int main(void) { printf("%d\n", one(5)); return 0; }
