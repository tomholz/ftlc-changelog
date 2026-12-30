#include <stdio.h>
int scaled(int);
int main(void) {
    for (int k = 0; k < 11; ++k) printf("%d ", scaled(k));
    printf("%d\n", scaled(-1));
}
