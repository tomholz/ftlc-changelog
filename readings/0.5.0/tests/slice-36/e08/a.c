#include <math.h>
static double hyp(double a, double b) { return sqrt(a * a + b * b); }
double f(void) { double x = 3; x += 2; return hyp(x, 12) + 1; }
