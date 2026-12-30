#include <stdio.h>
_Atomic volatile double d = 1.5;
int main(void) {
    d += 1; d *= 2;
    printf("%g\n", d);
    return 0;
}
