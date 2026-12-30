#include <stdio.h>
int pick(int);
int main(void) {
    for (int k = -2; k < 7; ++k) printf("%d ", pick(k));
    printf("%d %d\n", pick(-2147483647 - 1), pick(2147483647));
}
