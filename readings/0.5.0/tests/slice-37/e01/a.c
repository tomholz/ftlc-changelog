/* A square root whose argument becomes a constant after inlining. */
#include <math.h>
static double hyp(double a, double b) { return sqrt(a * a + b * b); }
double g(void) { return hyp(3.0, 4.0); }
