#include <stdio.h>
int weight(int);
int main(void) {
    for (int k = -2; k < 9; ++k) printf("%d ", weight(k));
    printf("%d %d\n", weight(-2147483647 - 1), weight(2147483647));
}
