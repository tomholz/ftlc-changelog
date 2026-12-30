#include <complex>
#include <cstdio>
using C = std::complex<long double>;
static void p(const char* n, C z) { std::printf("%s %.18Lg %.18Lg\n", n, z.real(), z.imag()); }
int main() {
  C z(0.7L, 0.3L);
  p("exp", std::exp(z)), p("sin", std::sin(z)), p("cos", std::cos(z)), p("tan", std::tan(z));
  p("sinh", std::sinh(z)), p("cosh", std::cosh(z)), p("tanh", std::tanh(z));
  p("big", std::exp(C(2000, 1)));
}
