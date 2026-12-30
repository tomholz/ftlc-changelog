#include <stdio.h>
int code(int);
int unusual(int k) { return -k; }
int main(void) {
    for (int k = -2; k < 9; ++k) printf("%d ", code(k));
    printf("%d\n", code(1000));
}
