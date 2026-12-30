#include <stdio.h>
__attribute__((noinline)) int is_null(int a[static 4]) { return a == 0; }
int main(void) {
    int *volatile p = 0;
    printf("%d\n", is_null(p));
    return 0;
}
