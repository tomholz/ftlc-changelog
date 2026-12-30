#include <complex>
#include <cstdio>
int main() { const std::complex<double> c(1, 2); c += 1.0; std::printf("%g\n", c.real()); }
