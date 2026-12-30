#include <cmath>
#include <cstdio>
int main() {
  int bad = 0;
  double worst = 0;
  for (int i = 1; i < 25000; i++) {
    volatile double x = i * 1e-5;
    double r = std::cosh(x);
    if (r != (double)std::cosh((long double)x)) bad++;
    double err = (double)std::fabs((long double)r - std::cosh((long double)x)) * 0x1p52;
    if (err > worst) worst = err;
  }
  std::printf("%d %.3f\n", bad, worst);
}
