#include <stdio.h>
static _Alignas(32768) int never_used[4] = {1, 2, 3, 4};
int main(void) { puts("ok"); return 0; }
