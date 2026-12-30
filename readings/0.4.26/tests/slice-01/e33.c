#include <stdio.h>
int main(int c, char **v) {
    int n = 9, x[4] = {0};
    int (*vla)[n] = 0;
    int (*fix)[4] = &x;
    printf("%d %d\n", (int)(sizeof(*(c ? vla : fix)) / sizeof(int)), (int)(sizeof(*(c ? fix : vla)) / sizeof(int)));
}
