#include <stdio.h>
long odd(long n, long acc);
long even(long n, long acc) {
    if (n == 0) return acc;
    __attribute__((musttail)) return odd(n - 1, acc + 1);
}
long odd(long n, long acc) {
    if (n == 0) return -acc;
    [[gnu::musttail]] return even(n - 1, acc + 1);
}
int main(void) { printf("%ld\n", even(20000000, 0)); }
