#include <stdio.h>
__attribute__((noinline)) int f(int x) {
    if (x == 1 || x == 50 || x == 900 || x == 7000) return printf("a");
    if (x == 33 || x == 420 || x == 5000 || x == 90000) return printf("bb");
    return x * 7;
}
int main(void) { printf(" %d\n", f(1) + f(420) + f(7)); }
