#include <cmath>
#include <cstdio>
int main() {
  double (*f)(double, double) = std::fmin;
  double (*g)(double, double) = std::fmax;
  std::printf("%g %g %g\n", f(1, 2), g(1, 2), std::fmax({}, 3.0));
}
