#include <stdio.h>
volatile _Atomic int i = 1;
int main(void) {
    i += 2; i++; i |= 8;
    printf("%d\n", i);
    return 0;
}
