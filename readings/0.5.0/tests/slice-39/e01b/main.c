#include <stdio.h>
double factor(unsigned, double);
int main(void) {
    for (unsigned k = 8; k < 18; ++k) printf("%g ", factor(k, 100.0));
    printf("%g\n", factor(4294967295u, 1.5));
}
