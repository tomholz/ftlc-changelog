#include <stdio.h>
int main(void) {
    int n = 3, calls = 0;
    int (*p)[n] = 0;
    int a[2][n];
    __typeof__((calls++, p)) q = &a[0];
    int (*(*pp))[n] = &p;
    __typeof__(*(calls++, pp)) r = q;
    printf("%d %d\n", calls, (int)(sizeof *r / sizeof(int)));
}
