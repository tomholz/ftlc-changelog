#include <complex.h>
#include <stdio.h>
#define STR2(x) #x
#define STR(x) STR2(x)
#undef I
int main(void) {
    puts(STR(complex));
#undef complex
    int complex = 3;
    printf("%d\n", complex);
    return 0;
}
