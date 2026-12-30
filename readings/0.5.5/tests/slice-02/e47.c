#include <stdio.h>
typedef __int128 v __attribute__((vector_size(32)));
int main(void) { v a = {3, -4}; v b = -a; printf("%d %d\n", (int)b[0], (int)b[1]); return 0; }
