#include <complex>
#include <iostream>
int main() {
  std::complex<float> f(1, 2);
  std::complex<double> d(3, 4);
  f += d;
  f *= d;
  f -= d;
  f /= std::complex<double>(0, 1);
  std::cout << f << '\n';
}
