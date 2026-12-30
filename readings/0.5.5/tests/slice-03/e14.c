#include <complex.h>
#undef complex
#include <stdio.h>
struct s { int complex; };
int main(void) { struct s x = {3}; int complex = x.complex + 1; double _Complex z = 2.0; printf("%d %g\n", complex, creal(z)); }
